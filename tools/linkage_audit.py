#!/usr/bin/env python3
"""List every function with the linkage its uses call for, and what differs.

A function used only in its own .c file is `static` and is in no header. A function another file
of its image, another image's table or a table elsewhere uses is extern, with one prototype in a
header that its definition and every user include, and no `extern` prototype in a .c file.

Actions (one per function, the first that applies):
  local-extern      a .c file prototypes a function defined in another file
  header-static     a header prototypes a function the unit defines `static`
  should-be-static  extern, used only in its own file
  needs-extern      `static`, used from another file or image
  duplicate-proto   more than one header prototype
  no-header-proto   extern, used elsewhere, no header prototype
  implicit-proto    a prototype with empty parentheses
  asm-reached       extern, no C use anywhere, only assembly or another image's table reaches it
  unreferenced      extern, no use at all and no prototype (a static one would be dropped)
  unused-export     extern, no use anywhere, a prototype in a header: the module's API, kept
  ok                nothing differs

Usage: tools/linkage_audit.py [--tsv PATH] [--asm]

--asm also reads build/asm (present once a disc is extracted) for callers no C file shows.
"""

from __future__ import annotations

import collections
import re
import sys
from pathlib import Path

import check_linkage as cl
from bof3.core.io import repo_layout
from bof3.source import ctext, decls

ACTIONS = (
    "local-extern",
    "header-static",
    "should-be-static",
    "needs-extern",
    "duplicate-proto",
    "no-header-proto",
    "implicit-proto",
)
COLUMNS = (
    "image",
    "file",
    "function",
    "uses_in_file",
    "uses_elsewhere",
    "linkage_now",
    "linkage_wanted",
    "prototype_location",
    "action",
)


def asm_references(
    root: Path, images: set[str], c_names: set[str], stems: set[str]
) -> dict[str, set[str]]:
    """Return image -> names that assembly with no C definition (build/asm, if present) refers to."""
    found: dict[str, set[str]] = {}
    for image in images:
        names: set[str] = set()
        for path in (root / "build/asm" / image).glob("*.s"):
            if path.stem in c_names or path.stem in stems:
                continue
            for line in path.read_text(errors="replace").split("\n"):
                if line.lstrip().startswith(
                    ("glabel", "endlabel", "nonmatching", "#", ".size", ".type")
                ):
                    continue
                names.update(cl.IDENT.findall(line.split("#")[0]))
        found[image] = names
    return found


def audit(root: Path, use_asm: bool = False) -> list[dict[str, str]]:
    texts = {n: ctext.read(root, n) for n in ctext.tracked_c(root)}
    rows, borrowed = cl.symbol_rows(root)
    images = cl.image_of(root)
    return classify(texts, rows, borrowed, images, root if use_asm else None)


def classify(
    texts: dict[str, str],
    rows: dict[str, set[str]],
    borrowed: dict[str, set[str]],
    images: dict[str, str],
    asm_root: Path | None = None,
    tree: decls.Tree | None = None,
) -> list[dict[str, str]]:
    """Return one row per function; texts maps path to source, images maps a unit to its image."""
    if tree is None:
        texts = {n: cl.drop_dead(t) for n, t in texts.items()}
        tree = decls.Tree(texts)
    cl.BODIES.clear()
    for found in tree.decls.values():
        for d in found:
            if (
                d.kind == "def"
                and "/shared/" in d.file
                and not ({"inline", "INLINE"} & cl.marks(texts, d))
            ):
                cl.BODIES.add(d.file)
    units = sorted(n for n in texts if n.endswith(".c") and not n.endswith(".inc.c"))
    closure = {u: tree.closure(u) for u in units}
    units_including: dict[str, list[str]] = collections.defaultdict(list)
    for u in units:
        for f in closure[u]:
            units_including[f].append(u)
    body = {u: sorted(f for f in closure[u] if not cl.is_header(f)) for u in units}
    count = {}
    for u in units:
        c: collections.Counter[str] = collections.Counter()
        for f in body[u]:
            c.update(cl.IDENT.findall(tree.stripped[f]))
        count[u] = c
    macro_names: dict[str, set[str]] = {}
    for f, t in texts.items():
        if cl.is_header(f):
            text = " ".join(
                re.findall(r"^[ \t]*#[ \t]*define[^\n]*(?:\\\n[^\n]*)*", t, re.M)
            )
            macro_names[f] = set(cl.IDENT.findall(text))
    defined_in = collections.defaultdict(set)
    for name, found in tree.decls.items():
        for d in found:
            if d.kind == "def":
                defined_in[name].update(units_including.get(d.file, ()))
    table_users = collections.defaultdict(set)
    for image, names in rows.items():
        for n in names:
            table_users[n].add(image)
    c_names = {n for n, f in tree.decls.items() if any(d.kind == "def" for d in f)}
    stems = {Path(u).stem for u in units}
    asm = (
        asm_references(asm_root, set(images.values()), c_names, stems)
        if asm_root
        else {}
    )
    out = []
    for name, found in sorted(tree.decls.items()):
        if name in tree.macros:
            continue
        defs = [d for d in found if d.kind == "def" and not cl.is_header(d.file)]
        if not defs or any(d.file.endswith(".inc.c") for d in defs):
            continue
        d = defs[0]
        if d.file in cl.BODIES:
            continue
        owners = sorted(u for u in units if d.file in closure[u])
        if not owners:
            continue
        home = images.get(owners[0], "")
        marks = cl.marks(texts, d)
        seen = set().union(*(closure[u] for u in owners))
        same = {u for u in units if images.get(u) == home}
        protos = [
            p
            for p in found
            if p.kind == "proto"
            and (p.file in seen or p.file in {b for u in same for b in body[u]})
        ]
        header_protos = sorted({p.file for p in protos if cl.is_header(p.file)})
        c_protos = sorted({p.file for p in protos if not cl.is_header(p.file)})
        decl_in_body = sum(1 for x in found if x.file in body[owners[0]])
        in_file = max(0, count[owners[0]][name] - decl_in_body)
        users = sorted(
            u
            for u in units
            if u in same
            and u not in owners
            and count[u][name]
            and u not in defined_in[name]
        )
        macro_use = any(
            name in macro_names.get(h, ())
            for u in same
            if u not in owners
            for h in closure[u]
        )
        abroad = sorted(
            u
            for u in units
            if u not in same and count[u][name] and u not in defined_in[name]
        )
        own_images = {images.get(u) for u in defined_in[name]}
        rows_using = sorted(k for k in table_users.get(name, ()) if k not in own_images)
        by_alias = [k for k in rows_using if name in borrowed.get(k, ())]
        c_elsewhere = len(users) + macro_use + len(by_alias)
        asm_reached = (
            len(rows_using) - len(by_alias) + (name in asm.get(home, ())) + len(abroad)
        )
        elsewhere = c_elsewhere + asm_reached
        now = "static" if "static" in marks else "extern"
        wanted = "extern" if c_elsewhere else ("static" if in_file else "extern")
        stray = [f for f in c_protos if f not in {x.file for x in defs}]
        if stray:
            action = "local-extern"
        elif now == "extern" and not c_elsewhere and in_file and not asm_reached:
            action = "should-be-static"
        elif now == "extern" and not c_elsewhere and header_protos:
            action = "unused-export"
        elif now == "extern" and not c_elsewhere and asm_reached:
            action = "asm-reached"
        elif now == "extern" and not c_elsewhere:
            action = "unreferenced"
        elif now == "static" and c_elsewhere:
            action = "needs-extern"
        elif now == "static" and header_protos:
            action = "header-static"
        elif any(
            len(
                {
                    p.file
                    for p in protos
                    if cl.is_header(p.file) and p.file in closure[u]
                }
            )
            > 1
            for u in owners
        ):
            action = "duplicate-proto"
        elif (users or macro_use) and not header_protos:
            action = "no-header-proto"
        elif any(
            p.unspecified for p in protos if p.params == () and cl.is_header(p.file)
        ):
            action = "implicit-proto"
        else:
            action = "ok"
        out.append(
            {
                "image": home,
                "file": d.file,
                "function": name,
                "uses_in_file": str(in_file),
                "uses_elsewhere": str(elsewhere),
                "linkage_now": now,
                "linkage_wanted": wanted,
                "prototype_location": ",".join(header_protos + stray) or "-",
                "action": action,
            }
        )
    return out


def main() -> int:
    args = sys.argv[1:]
    if args[:1] in (["-h"], ["--help"]):
        print(__doc__.strip())
        return 0
    result = audit(repo_layout().root, "--asm" in args)
    if "--tsv" in args:
        path = Path(args[args.index("--tsv") + 1])
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(
            "\t".join(COLUMNS)
            + "\n"
            + "".join("\t".join(r[c] for c in COLUMNS) + "\n" for r in result)
        )
    tally = collections.Counter(r["action"] for r in result)
    print(f"functions\t{len(result)}")
    for action in (*ACTIONS, "unused-export", "asm-reached", "unreferenced", "ok"):
        print(f"{action}\t{tally[action]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
