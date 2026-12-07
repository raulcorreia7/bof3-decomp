#!/usr/bin/env python3
"""Make the functions only their own file uses `static`, one verified transaction per function.

One transaction is `static` on the definition, the function's header prototype removed and a
forward declaration where a caller precedes the definition. A function named by another source
file, header or image's symbol rows is not touched. A group of transactions is applied from the
original texts, the images its files belong to are built and sha1-checked, and a failing group is
bisected by transaction: a transaction is reverted by not applying it again. Each image that passes
is committed.

Usage: tools/static_transactions.py TSV PREFIX[,PREFIX...] LOG.json [--jobs N]

TSV is the output of `tools/linkage_audit.py --tsv`; run from the repository root after
`meson setup` so build/meson holds images.sha1.
"""

from __future__ import annotations

import csv
import json
import os
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

MARK = r"(?:MATCH |HAND_ASM |NON_MATCHING )?"
CRUMB = re.compile(
    r"/\*\s*(?:(?:func|D|jtbl)_[0-9A-F]{8}(?:\s*\([^()]*\))?\s*,?\s*)+\*/\s*$"
)
IDENT = re.compile(r"[A-Za-z_]\w*")


def stmt_end(lines: list[str], i: int) -> int:
    """Return the index of the line that ends the declaration starting at i."""
    j = i
    while j + 1 < len(lines) and not lines[j].rstrip().endswith((";", "{")):
        j += 1
    return j


def crumb_above(lines: list[str], k: int) -> tuple[int, str] | None:
    """Return the start line and text of the breadcrumb comment that ends on the line above k."""
    if k == 0 or not lines[k - 1].rstrip().endswith("*/"):
        return None
    start = k - 1
    while start > 0 and "/*" not in lines[start]:
        start -= 1
    text = "\n".join(lines[start:k])
    return (start, text) if CRUMB.fullmatch(text.strip()) else None


def make(texts: dict[str, str], row: dict[str, str]) -> dict[str, str] | None:
    """Return the new text of every file one transaction changes, or None if it cannot be made."""
    name, path = row["function"], row["file"]
    lines = texts[path].split("\n")
    di = next(
        (
            i
            for i, line in enumerate(lines)
            if re.match(r"^" + MARK + r"[A-Za-z_][\w \*]*\b" + name + r"\s*\(", line)
            and not line.rstrip().endswith(";")
            and not re.match(r"^" + MARK + r"static\b", line)
        ),
        None,
    )
    if di is None:
        return None
    out: dict[str, str] = {}
    marker = re.match(r"^(" + MARK + r")(.*)$", lines[di])
    sig = " ".join(x.strip() for x in lines[di : stmt_end(lines, di) + 1])
    sig = re.sub(r"/\*.*?\*/", "", sig).split("{")[0].strip()
    sig = re.sub(r"^(MATCH|HAND_ASM|NON_MATCHING)\s+", "", sig)
    sig = re.sub(r"\s+", " ", sig)
    lines[di] = marker[1] + "static " + marker[2]
    crumb = None
    for header in row["prototype_location"].split(","):
        if header == "-" or not header.endswith(".h"):
            continue
        if not header.startswith(("src/", "include/")):
            return None
        body = out.get(header, texts[header]).split("\n")
        k, found = 0, False
        while k < len(body):
            if re.match(
                r"^(?:extern\s+)?[A-Za-z_][\w \*]*\b" + name + r"\s*\(", body[k]
            ):
                end = stmt_end(body, k)
                if body[end].rstrip().endswith(";"):
                    above = crumb_above(body, k)
                    start = above[0] if above else k
                    crumb = crumb or (above[1] if above else None)
                    del body[start : end + 1]
                    found = True
                    k = start
                    continue
            k += 1
        if not found:
            return None
        out[header] = "\n".join(body)
    if crumb and not crumb_above(lines, di):
        lines[di:di] = crumb.split("\n")
    use = next(
        (
            i
            for i, line in enumerate(lines[:di])
            if re.search(r"\b" + name + r"\b", re.sub(r"/\*.*?\*/", "", line))
            and not line.lstrip().startswith(("#", "/*", "*", "static "))
        ),
        None,
    )
    if use is not None:
        incs = [i for i, x in enumerate(lines) if x.startswith("#include")]
        first = next(
            (
                i
                for i, x in enumerate(lines)
                if i not in incs and x and not x.startswith(("#", "/*", "*", "//", " "))
            ),
            len(lines),
        )
        near = [i for i in incs if i < first] or incs
        at = near[-1] if near else -1
        lines[at + 1 : at + 1] = ["", "static " + sig + ";"]
    out[path] = "\n".join(lines)
    return out


def named_elsewhere(
    row: dict[str, str],
    words: dict[str, set[str]],
    toml: dict[str, str],
    defines: dict[str, set[str]] | None = None,  # file -> names its units define
) -> str | None:
    """Return a file that uses the function besides its own file and prototype headers.

    A comment and a file every including unit defines the name in are not uses."""
    name = row["function"]
    own = {row["file"], *(h for h in row["prototype_location"].split(",") if h != "-")}
    for other, found in words.items():
        if other not in own and name in found:
            if name not in (defines or {}).get(other, ()):
                return other
    own_toml = row["image"].replace("/", "+") + ".toml"
    for fname, text in toml.items():
        if fname != own_toml and re.search(r"\b" + re.escape(name) + r"\b", text):
            return fname
    return None


class Run:
    """The tree, its images and the transactions being tried."""

    def __init__(self, root: Path, jobs: str) -> None:
        sys.path.insert(0, str(root / "tools"))
        import check_linkage as cl
        from bof3.source import ctext, decls

        self.root, self.jobs = root, jobs
        self.images = cl.image_of(root)
        self.sha = {}
        sums = (root / "build/meson/tools/build/emit/images.sha1").read_text()
        for line in sums.split("\n"):
            if line.strip():
                self.sha[Path(line.split("  ", 1)[1]).name] = line
        paths = [*root.glob("src/**/*.[ch]"), *root.glob("include/**/*.h")]
        self.orig = {
            str(p.relative_to(root)): p.read_text(errors="replace") for p in paths
        }
        self.words = {
            f: set(IDENT.findall(re.sub(r"/\*.*?\*/|//[^\n]*", "", t, flags=re.S)))
            for f, t in self.orig.items()
        }
        self.defines = {
            f: set(
                re.findall(
                    r"^(?:MATCH |HAND_ASM |NON_MATCHING )?(?:static )?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*$",
                    t,
                    flags=re.M,
                )
            )
            for f, t in self.orig.items()
        }
        self.toml = {
            p.name: p.read_text() for p in (root / "config/symbols").glob("*.toml")
        }
        self.units = sorted(
            n for n in self.orig if n.endswith(".c") and not n.endswith(".inc.c")
        )
        self.defined_by_header: dict[str, set[str]] | None = None
        self.tree = decls.Tree(
            {n: cl.drop_dead(ctext.read(root, n)) for n in ctext.tracked_c(root)}
        )
        self.closures: dict[str, set[str]] = {}
        self.changed: set[str] = set()

    def header_defines(self) -> dict[str, set[str]]:
        """Map each file to the names every unit that includes it defines."""
        if self.defined_by_header is None:
            found: dict[str, set[str]] = {}
            for u in self.units:
                names = set().union(
                    *(self.defines.get(f, set()) for f in self.closure(u))
                )
                for f in self.closure(u):
                    found[f] = found[f] & names if f in found else set(names)
            self.defined_by_header = found
        return self.defined_by_header

    def closure(self, unit: str) -> set[str]:
        if unit not in self.closures:
            self.closures[unit] = self.tree.closure(unit)
        return self.closures[unit]

    def images_of(self, row: dict[str, str], files: set[str]) -> set[str]:
        found = {row["image"]}
        for header in files:
            if header.endswith(".h"):
                found |= {
                    self.images.get(u, row["image"])
                    for u in self.units
                    if header in self.closure(u)
                }
        return found

    def build_ok(self, images: set[str]) -> bool:
        bins = [image.replace("/", "+") + ".bin" for image in images]
        if any(b not in self.sha for b in bins):
            return False
        env = {**os.environ, "BOF3_CC_CACHE": "0"}
        built = subprocess.run(
            ["ninja", "-C", "build/meson", "-j", self.jobs, "-k", "0", *sorted(bins)],
            capture_output=True,
            text=True,
            env=env,
            cwd=self.root,
            check=False,
        )
        if built.returncode:
            return False
        lines = "\n".join(self.sha[b] for b in bins) + "\n"
        checked = subprocess.run(
            ["sha1sum", "--quiet", "-c"],
            input=lines,
            capture_output=True,
            text=True,
            check=False,
        )
        return checked.returncode == 0

    def apply(self, txns: list[dict]) -> tuple[set[str], list[dict]]:
        """Write the original files plus these transactions; return the images they touch."""
        cur = dict(self.orig)
        touched: set[str] = set()
        images: set[str] = set()
        done = []
        for t in txns:
            out = make(cur, t["row"])
            if out is None:
                t["status"] = "kept: edit not generated"
                continue
            cur.update(out)
            touched |= set(out)
            images |= self.images_of(t["row"], set(out))
            done.append(t)
        for f in self.changed | touched:
            (self.root / f).write_text(cur.get(f, self.orig[f]))
        self.changed = touched
        return images, done

    def passes(self, txns: list[dict]) -> bool:
        images, done = self.apply(txns)
        return len(done) == len(txns) and self.build_ok(images)

    def solve(self, sub: list[dict], accepted: list[dict]) -> list[dict]:
        """Return accepted plus the transactions of sub that keep every image's bytes."""
        if not sub:
            return accepted
        if self.passes(accepted + sub):
            return accepted + sub
        if len(sub) == 1:
            sub[0]["status"] = "kept: bytes or build differ"
            return accepted
        half = len(sub) // 2
        return self.solve(sub[half:], self.solve(sub[:half], accepted))


def commit(image: str) -> None:
    subprocess.run(["git", "add", "-A", "src", "include"], check=True)
    subprocess.run(
        [
            "git",
            "commit",
            "-qm",
            f"refactor({image.split('/')[1]}): make the functions only their own file uses static",
        ],
        check=True,
    )


def main() -> int:
    args = sys.argv[1:]
    jobs = args[args.index("--jobs") + 1] if "--jobs" in args else "6"
    tsv, prefixes, log_path = args[0], tuple(args[1].split(",")), args[2]
    run = Run(Path.cwd(), jobs)
    with open(tsv, encoding="utf-8") as fh:
        rows = [
            r
            for r in csv.DictReader(fh, delimiter="\t")
            if r["action"] == "should-be-static" and r["file"].startswith(prefixes)
        ]
    log, txns = [], []
    for r in rows:
        t = {
            "function": r["function"],
            "file": r["file"],
            "image": r["image"],
            "row": r,
        }
        why = named_elsewhere(r, run.words, run.toml, run.header_defines())
        if why:
            t["status"] = f"kept: named in {why}"
            log.append(t)
        elif make(run.orig, r) is None:
            t["status"] = "kept: edit not generated"
            log.append(t)
        else:
            txns.append(t)
    by_image = defaultdict(list)
    for t in txns:
        by_image[t["image"]].append(t)
    accepted: list[dict] = []
    for image, group in sorted(by_image.items()):
        before = len(accepted)
        accepted = run.solve(group, accepted)
        run.apply(accepted)
        print(image, len(accepted) - before, "of", len(group), flush=True)
        if len(accepted) > before:
            commit(image)
    for t in accepted:
        t["status"] = "static"
    everything = txns + log
    for t in everything:
        t.pop("row", None)
    Path(log_path).write_text(json.dumps(everything, indent=1), encoding="utf-8")
    print(Counter(t.get("status", "?") for t in everything))
    return 0


if __name__ == "__main__":
    sys.exit(main())
