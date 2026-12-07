#!/usr/bin/env python3
"""Fail when a function's linkage disagrees with where it is declared, defined and used.

Rules, each one line per hit:

1. static-vs-header: a header prototypes a function the unit defines `static`, or a header holds a
   non-inline `static` prototype.
2. static-used-elsewhere: a `static` function whose name another unit, or another image's symbol
   table, uses. Only an extern function can be linked from there.
3. proto-without-body: a header prototypes a function that no source, INCLUDE_ASM or symbol-table
   row defines (the SDK headers in include/psyq/ are the library's own).
4. no-prototype: a unit calls a function from another unit that no header it includes declares, or
   that only an `extern` inside a .c declares.
5. two-signatures: two headers prototype one function with different signatures.
6. header-body: a header defines a non-inline function (a body file under a `shared/` folder is
   included at file level and is not a header).
7. local-extern, needs-extern, duplicate-proto, no-header-proto, implicit-proto: the per-function
   rule of tools/linkage_audit.py. One prototype in the owning module's header, none inside a .c
   file, `static` only for what no other file or image uses, and no empty-parentheses prototype.
   A function that must stay as it is has a row `function<TAB>image<TAB>reason` in
   config/kept/linkage.tsv; the check prints each reason, and a row without one fails.

Usage: tools/check_linkage.py [--count]
"""

from __future__ import annotations

import collections
import re
import sys
from pathlib import Path

import check_sources
from bof3.core.io import repo_layout
from bof3.source import ctext, decls

RULES = (
    "static-vs-header",
    "static-used-elsewhere",
    "proto-without-body",
    "no-prototype",
    "two-signatures",
    "header-body",
)
AUDITED = (
    "local-extern",
    "needs-extern",
    "duplicate-proto",
    "no-header-proto",
    "implicit-proto",
)
KEPT = "config/kept/linkage.tsv"
ADDRESS = re.compile(r"(?:func|D|jtbl|jpt)_[0-9A-F]{8}")
IDENT = re.compile(r"[A-Za-z_]\w*")
ROW = re.compile(r"^(\w+)\s*=\s*\{([^\n]*)", re.M)
INCLUDE_ASM = re.compile(r"\bINCLUDE_ASM\s*\(\s*(\w+)\s*\)")


def drop_dead(text: str) -> str:
    """Blank every `#if 0` block, keeping the line numbers."""
    out, depth, dead = [], 0, 0
    for line in text.split("\n"):
        word = re.match(r"\s*#\s*(if|ifdef|ifndef|else|endif)\b\s*(\S*)", line)
        if word:
            if word[1] == "else":
                if dead == depth:
                    dead = 0
                out.append("")
                continue
            if word[1] == "endif":
                depth -= 1
                if dead and depth < dead:
                    dead = 0
                    out.append("")
                    continue
            else:
                depth += 1
                if not dead and word[1] == "if" and word[2] == "0":
                    dead = depth
        out.append("" if dead else line)
    return "\n".join(out)


BODIES: set[str] = set()


def is_header(path: str) -> bool:
    return path.endswith(".h") and path not in BODIES


def marks(texts: dict[str, str], d: decls.Decl) -> set[str]:
    """Return the storage words written on the declaration's line (or the line above it)."""
    lines = texts[d.file].split("\n")
    text = lines[d.line - 1]
    if re.match(r"\s*\w+\s*\(", text) and d.line > 1:
        text = lines[d.line - 2] + " " + text
    head = text.split("(")[0]
    return set(re.findall(r"\b(static|extern|inline|INLINE)\b", head))


def image_of(root: Path) -> dict[str, str]:
    """Return unit path -> image id (`emi/etc/game/00`), from the Splat layouts."""
    found = {}
    for folder, (layout, names) in check_sources.images(root).items():
        image_id = layout.removeprefix("config/").removesuffix("/splat.yaml")
        for stem in names:
            found[f"src/{folder}/{stem}.c"] = image_id
    return found


def symbol_rows(root: Path) -> tuple[dict[str, set[str]], dict[str, set[str]]]:
    """Return image -> names its symbol table lists, and image -> the names it borrows from a sibling."""
    rows: dict[str, set[str]] = {}
    borrowed: dict[str, set[str]] = {}
    for table in sorted((root / "config/symbols").glob("*.toml")):
        key = table.stem.replace("+", "/")
        found = ROW.findall(table.read_text(encoding="utf-8"))
        rows[key] = {n for n, _ in found}
        borrowed[key] = {n for n, rest in found if "alias = true" in rest}
    return rows, borrowed


def find(root: Path) -> dict[str, list[str]]:
    texts = {n: ctext.read(root, n) for n in ctext.tracked_c(root)}
    rows, borrowed = symbol_rows(root)
    return analyze(texts, rows, borrowed, image_of(root))


def analyze(
    texts: dict[str, str],
    rows: dict[str, set[str]],
    borrowed: dict[str, set[str]],
    images: dict[str, str],
    tree: decls.Tree | None = None,
) -> dict[str, list[str]]:
    """Return the hits of every rule; texts maps path to source, images maps a unit to its image."""
    if tree is None:
        texts = {n: drop_dead(t) for n, t in texts.items()}
        tree = decls.Tree(texts)
    BODIES.clear()
    for found_decls in tree.decls.values():
        for d in found_decls:
            if (
                d.kind == "def"
                and "/shared/" in d.file
                and not ({"inline", "INLINE"} & marks(texts, d))
            ):
                BODIES.add(d.file)
    units = sorted(n for n in texts if n.endswith(".c") and not n.endswith(".inc.c"))
    closure = {u: tree.closure(u) for u in units}
    units_including: dict[str, list[str]] = collections.defaultdict(list)
    for u in units:
        for f in closure[u]:
            units_including[f].append(u)
    image = lambda path, _keys=None: images.get(path, "")  # noqa: E731
    keys = None
    named_in_rows = set().union(*rows.values()) if rows else set()
    asm_names = {m for n in units for m in INCLUDE_ASM.findall(texts[n])}
    found: dict[str, list[str]] = {rule: [] for rule in RULES}
    where = lambda d: f"{d.file}:{d.line}"  # noqa: E731
    info = {}
    defs_by_file: dict[str, set[str]] = collections.defaultdict(set)
    for name, found_decls in tree.decls.items():
        info[name] = [(d, marks(texts, d)) for d in found_decls]
        for d in found_decls:
            if d.kind == "def":
                defs_by_file[d.file].add(name)
    # What each unit's own text (the .c and the bodies it includes) refers to.
    body_files = {u: {f for f in closure[u] if not is_header(f)} for u in units}
    refs: dict[str, set[str]] = {}
    for u in units:
        names: set[str] = set()
        for f in body_files[u]:
            names.update(IDENT.findall(tree.stripped[f]))
        refs[u] = names
    unit_defs: dict[str, set[str]] = {}
    for u in units:
        u_defs: set[str] = set()
        for f in closure[u]:
            if f in defs_by_file:
                u_defs.update(defs_by_file[f])
        unit_defs[u] = u_defs
    public: dict[str, set[str]] = collections.defaultdict(set)
    for name, L in info.items():
        for d, m in L:
            if d.kind == "def" and "static" not in m:
                public[image(d.file, keys)].add(name)
    for name, L in sorted(info.items()):
        defs = [(d, m) for d, m in L if d.kind == "def"]
        protos = [(d, m) for d, m in L if d.kind == "proto"]
        header_protos = [(d, m) for d, m in protos if is_header(d.file)]
        # 1
        for p, m in header_protos:
            if "static" in m and not ({"inline", "INLINE"} & m):
                found[RULES[0]].append(
                    f"{where(p)}: {name}: static prototype in a header"
                )
            elif "static" not in m:
                for u in units_including.get(p.file, ()):
                    if any(
                        "static" in dm
                        and d.file in closure[u]
                        and not is_header(d.file)
                        for d, dm in defs
                    ):
                        d = next(
                            d
                            for d, dm in defs
                            if "static" in dm and d.file in closure[u]
                        )
                        found[RULES[0]].append(
                            f"{where(d)}: {name}: static, declared extern in {p.file}"
                        )
                        break
        # 2
        for d, m in defs:
            if "static" not in m or is_header(d.file):
                continue
            owners = set(units_including.get(d.file, ()))
            elsewhere = sorted(
                u
                for u in units
                if u not in owners
                and name in refs[u]
                and name not in unit_defs[u]
                and name not in public[image(u, keys)]
            )
            homes = {image(o, keys) for o in owners}
            defined_in = {image(u, keys) for u in units if name in unit_defs[u]}
            tables = sorted(
                k
                for k, v in borrowed.items()
                if name in v and k not in homes | defined_in
            )
            if elsewhere or tables:
                use = elsewhere[0] if elsewhere else f"the symbol table of {tables[0]}"
                found[RULES[1]].append(f"{where(d)}: {name}: static, used by {use}")
        # 3
        if name in tree.macros or name == "__asm__":
            continue
        if ADDRESS.fullmatch(name):
            pass
        elif (
            header_protos
            and not defs
            and name not in asm_names
            and name not in named_in_rows
        ):
            for p, m in header_protos:
                if not p.file.startswith("include/psyq/") and "static" not in m:
                    found[RULES[2]].append(
                        f"{where(p)}: {name}: no definition, no asm, no symbol row"
                    )
        # 5
        shapes = {}
        for p, _ in header_protos:
            if p.unspecified:
                continue
            if shapes and not any(
                p.file in closure[u]
                and any(q.file in closure[u] for q in shapes.values())
                for u in units
            ):
                continue
            shapes.setdefault((p.ret, tuple(t for t, _ in p.params if t != "void")), p)
        if len(shapes) > 1:
            first, *rest = shapes.values()
            for p in rest:
                found[RULES[4]].append(
                    f"{where(p)}: {name}: differs from {where(first)}"
                )
        # 6
        for d, m in defs:
            if is_header(d.file) and not ({"inline", "INLINE", "static"} & m):
                found[RULES[5]].append(f"{where(d)}: {name}: function body in a header")
    # 4
    reported = set()
    for call in tree.calls:
        if is_header(call.file):
            continue
        name = call.name
        L = info.get(name)
        if not L or (call.file, name) in reported:
            continue
        if not any(
            d.file.startswith("src/") or d.file.startswith("include/") for d, _ in L
        ):
            continue
        for u in units_including.get(call.file, ()):
            if name in unit_defs[u]:
                continue
            seen = [
                (d, m)
                for d, m in L
                if d.file in closure[u] and (is_header(d.file) or d.file == u)
            ]
            if any(is_header(d.file) for d, _ in seen):
                continue
            if (
                not any(d.kind == "def" for d, _ in L)
                and name not in asm_names
                and name not in named_in_rows
            ):
                continue
            reported.add((call.file, name))
            how = "only an extern in the .c" if seen else "no prototype"
            found[RULES[3]].append(f"{call.file}:{call.line}: {name}: {how}")
            break
    return found


def kept_rows(text: str) -> tuple[dict[tuple[str, str], str], list[str]]:
    """Return (function, image) -> reason, and the lines that name no reason."""
    kept: dict[tuple[str, str], str] = {}
    bad: list[str] = []
    for line in text.split("\n"):
        if not line.strip() or line.startswith("#"):
            continue
        parts = line.split("\t")
        if len(parts) < 3 or not parts[2].strip():
            bad.append(f"{KEPT}: no reason: {line}")
            continue
        kept[(parts[0], parts[1])] = parts[2].strip()
    return kept, bad


def audited(
    kept_text: str, rows: list[dict[str, str]]
) -> tuple[dict[str, list[str]], list[str]]:
    """Return the hits of the per-function rule by name, and the notes that explain the kept rows."""
    kept, bad = kept_rows(kept_text)
    found: dict[str, list[str]] = {rule: [] for rule in (*AUDITED, "linkage-kept")}
    found["linkage-kept"].extend(bad)
    seen: set[tuple[str, str]] = set()
    notes = []
    for r in rows:
        if r["action"] not in AUDITED:
            continue
        key = (r["function"], r["image"])
        if key in kept:
            seen.add(key)
            notes.append(
                f"{r['action']}: {r['function']} ({r['image']}) kept: {kept[key]}"
            )
        else:
            found[r["action"]].append(
                f"{r['file']}: {r['function']}: {r['action']}, prototypes {r['prototype_location']}"
            )
    for function, image in sorted(set(kept) - seen):
        found["linkage-kept"].append(f"{KEPT}: stale row: {function} ({image})")
    return found, notes


def main() -> int:
    args = sys.argv[1:]
    if args[:1] in (["-h"], ["--help"]):
        print(__doc__.strip())
        return 0
    root = repo_layout().root
    texts = {n: drop_dead(ctext.read(root, n)) for n in ctext.tracked_c(root)}
    rows, borrowed = symbol_rows(root)
    images = image_of(root)
    tree = decls.Tree(texts)
    found = analyze(texts, rows, borrowed, images, tree=tree)
    import linkage_audit

    path = root / KEPT
    extra, notes = audited(
        path.read_text(encoding="utf-8") if path.is_file() else "",
        linkage_audit.classify(texts, rows, borrowed, images, tree=tree),
    )
    found.update(extra)
    for note in notes:
        print(f"check-linkage: {note}")
    if "--count" in args:
        for rule in found:
            print(f"{rule}\t{len(found[rule])}")
        return 0
    total = 0
    for rule in found:
        for line in sorted(set(found[rule])):
            print(f"{rule}: {line}", file=sys.stderr)
            total += 1
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main())
