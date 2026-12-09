#!/usr/bin/env python3
"""Lay out the native build of the game C and report what keeps it from linking.

Usage: tools/build/native.py emit --output-dir DIR
       tools/build/native.py report --build-dir DIR [--nm NM] [--output FILE]

The native build compiles every C unit of the resident images and of every image that links
against them, with ``TARGET_PSX=0`` and the host compiler, into one program. Overlays share load
addresses, so one name can mean an object in each of several images. ``emit`` gives each image a
namespace from ``config/symbols`` alone: ``DIR/<image>/prefix.h`` holds ``#define NAME
NAME__<image>`` for every name the image sees whose owner is not resident and whose name more than
one image's table holds. A name resolves to its owner as the PS1 link resolves it (the image's own
table, then the resident tables, then its Splat owners); a row whose address a later owner gives the
same name names that owner's object. Each unit compiles through ``DIR/<image>/<unit>.c``, which
includes the prefix and then the unit. ``DIR/<image>/data.c`` defines each data row the image owns
that no C defines (its address lies outside the image's C and code rows) from the row's type and
size, after the headers the image's units include, so the compiler checks each definition against
its declaration. A typedef row counts its PS1 elements with ``PSX_SIZEOF`` (``include/types.h``).
``DIR/sources.tsv`` lists ``WRAPPER UNIT_DIR IMAGE``.

``report`` builds the CMake target ``native_game`` with every unit it can compile, reads the
objects with ``nm`` and writes ``DIR/native-report.json``: compile errors, undefined data,
undefined functions, other undefined names and duplicate definitions, counted and grouped by the
image that owns each name. Then it tries the link (the target ``native``) and prints the counts.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path
from typing import NamedTuple

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.adapters.config import read_link
from bof3.core.io import repo_layout
from bof3.link.inputs import write_if_changed
from bof3.link.symbols import Entry, link_owners, load
from build.emit_images import included_headers, layout_rows
from build.emit_units import rows as unit_rows

SEPARATOR = "__"
ADDRESS_FUNC = re.compile(r"^(?:[A-Z][A-Z0-9]*_)*func_[0-9A-Fa-f]{8}$")
ADDRESS_DATA = re.compile(r"^(?:[A-Z][A-Z0-9]*_)*(?:D|jtbl)_[0-9A-Fa-f]{8}$")
FUNC_ROW = re.compile(r"^FUNC\(0x([0-9A-F]+), 0x[0-9A-F]+, (\w+)\)$", re.MULTILINE)
FAILED = re.compile(r"^FAILED: (?:\[code=\d+\] )?(\S+)")
ERROR = re.compile(r"^(\S+?):\d+(?::\d+)?: (?:fatal )?(?:error|Error): (.*)$")
#: Names the host compiler's runtime defines (``__stack_chk_fail``, the PIC offset table).
RESERVED = re.compile(r"^(?:__|_GLOBAL_OFFSET_TABLE_$)")
#: The ISO C library functions PsyQ also links; the host C library defines them.
HOSTED = frozenset(
    "memchr memcpy memmove memset printf puts rand setjmp sprintf strcat strcmp strcpy strlen"
    " strncmp strncpy".split()
)
DEFINED_TYPES = frozenset("ABCDGRSTVW")
#: Layout rows whose bytes come from C (or are code): their rows need no generated definition.
C_KINDS = frozenset({"c", ".data", ".rodata", "asm", "o"})
#: The PS1 size of each scalar row type; a pointer type (``Actor*``) is 4 bytes.
SCALAR_SIZES = {
    **dict.fromkeys(("u8", "s8", "vu8", "vs8", "char"), 1),
    **dict.fromkeys(("u16", "s16", "vu16", "vs16"), 2),
    **dict.fromkeys(("u32", "s32", "vu32", "vs32", "f32"), 4),
    **dict.fromkeys(("u64", "s64", "vu64", "vs64", "f64"), 8),
}


def slug(image: str) -> str:
    """Return the identifier suffix of an image: ``emi/battle/battle/03`` -> ``emi_battle_battle_03``."""
    return re.sub(r"\W", "_", image)


def flat(image: str) -> str:
    return image.replace("/", "+")


def native_images(root: Path, images: list[str]) -> list[str]:
    """Return the images of the native program: the resident ones and those that link against them."""
    resident = {r["target"] for r in read_link(root).get("resident", ())}
    return [
        image
        for image in images
        if image in resident or resident & set(link_owners(root, image))
    ]


class World(NamedTuple):
    """What the generator reads once: the rows, the native images and where each image lies."""

    tables: dict[str, list[Entry]]
    images: list[str]
    ranges: dict[str, tuple[int, int]]
    holders: dict[str, list[tuple[str, int]]]
    functions: dict[str, list[tuple[int, str]]]


def world(root: Path, images: list[str], images_dir: Path | None = None) -> World:
    """Read the rows, each image's address range and (from ``emit_images`` headers) its functions."""
    from bof3.resolve.layout import read_splat
    from bof3.resolve.registry import load_target_manifests

    tables = load(root)
    manifests = load_target_manifests(root)
    ranges = {}
    for image in images:
        rows = layout_rows(read_splat(root / manifests[image].splat)[1])
        ranges[image] = (rows[0][0], rows[-1][0])
    holders: dict[str, list[tuple[str, int]]] = defaultdict(list)
    for image in images:
        for e in tables.get(image, ()):
            if not e.alias:
                holders[e.name].append((image, e.addr))
    functions: dict[str, list[tuple[int, str]]] = {}
    for image in images:
        path = images_dir / f"{flat(image)}.image.h" if images_dir else None
        text = path.read_text(encoding="utf-8") if path and path.is_file() else ""
        functions[image] = [(int(a, 16), n) for a, n in FUNC_ROW.findall(text)]
    return World(tables, images, ranges, holders, functions)


def owners(root: Path, w: World, image: str) -> dict[str, str]:
    """Return the owning image of each name an image sees, as the PS1 link resolves it.

    The image's own table comes first, then the resident tables, then its Splat owners. Among the
    owners that give the name the first owner's address, the one whose range holds the address owns
    it, else the last. A row of the image's own table outside its own range is the object of the
    native image that holds the same name at the same address inside its range.
    """
    found: dict[str, list[tuple[str, int]]] = defaultdict(list)
    for owner in link_owners(root, image):
        for e in w.tables.get(owner, ()):
            if not e.alias:
                found[e.name].append((owner, e.addr))
    out = {}
    lo, hi = w.ranges.get(image, (0, 0))
    for name, places in found.items():
        addr = places[0][1]
        same = [o for o, at in places if at == addr]
        inside = [
            o for o in same if o in w.ranges and w.ranges[o][0] <= addr < w.ranges[o][1]
        ]
        owner = inside[0] if inside else same[-1]
        if owner == image and not lo <= addr < hi:
            owner = next(
                (
                    other
                    for other, at in w.holders.get(name, ())
                    if other != image
                    and at == addr
                    and w.ranges[other][0] <= addr < w.ranges[other][1]
                ),
                owner,
            )
        out[name] = owner
    return out


def namespaces(root: Path, w: World) -> dict[str, dict[str, str]]:
    """Return, per image, each name it sees that the native build spells with its owner's suffix."""
    resident = {r["target"] for r in read_link(root).get("resident", ())}
    held = Counter(
        name
        for image in w.images
        for name in {e.name for e in w.tables.get(image, ()) if not e.alias}
    )

    def spell(name: str, owner: str) -> str:
        return (
            f"{name}{SEPARATOR}{slug(owner)}"
            if owner not in resident and held[name] > 1
            else name
        )

    out = {}
    for image in w.images:
        mine = owners(root, w, image)
        spelled = {n: spell(n, o) for n, o in mine.items() if spell(n, o) != n}
        out[image] = spelled
    return out


def c_spans(root: Path, image: str) -> list[tuple[int, int]]:
    """Return the ``[start, end)`` address spans of an image's layout that its C defines (or code)."""
    from bof3.resolve.layout import read_splat
    from bof3.resolve.registry import load_target_manifests

    rows = layout_rows(read_splat(root / load_target_manifests(root)[image].splat)[1])
    return [
        (at, rows[k + 1][0])
        for k, (at, kind, _) in enumerate(rows[:-1])
        if kind in C_KINDS
    ]


def definition(e: Entry) -> str | None:
    """Return the native definition of a row from its type and size; None when the row says too little."""
    width = 4 if e.type.endswith("*") else SCALAR_SIZES.get(e.type)
    if not e.type:
        return f"u8 {e.name}[0x{e.size:X}];" if e.size else None
    if width is None:
        if not e.size:
            return f"{e.type} {e.name};"
        return f"{e.type} {e.name}[0x{e.size:X} / PSX_SIZEOF({e.type})];"
    if not e.size or e.size == width:
        return f"{e.type} {e.name};"
    if e.size % width:
        return None
    return f"{e.type} {e.name}[0x{e.size // width:X}];"


def data_text(
    root: Path, w: World, image: str, sources: list[str], spelled: dict[str, str]
) -> tuple[str, list[str]]:
    """Return an image's generated data unit and the rows it cannot define."""
    spans = c_spans(root, image)
    mine = owners(root, w, image)
    lines, left = [], []
    for e in sorted(w.tables.get(image, ()), key=lambda e: e.addr):
        if e.alias or e.field or e.type == "func" or mine.get(e.name) != image:
            continue
        if spelled.get(e.name, e.name).split(SEPARATOR)[0] != e.name:
            continue
        if any(start <= e.addr < end for start, end in spans):
            continue
        text = definition(e)
        if text is None:
            left.append(f"{image} {e.name}: no type and no size")
        else:
            lines.append(text)
    included = list(
        dict.fromkeys(h for s in sources for h in included_headers(root / s, root))
    )
    head = [
        f"/* Generated by tools/build/native.py: the data of {image} that no C defines. */",
        '#include "prefix.h"',
        *(f'#include "{h.as_posix()}"' for h in included),
    ]
    return "\n".join([*head, "", *lines]) + "\n", left


def emit(root: Path, out: Path, images_dir: Path | None) -> int:
    """Write each image's prefix header, one wrapper per unit and ``sources.tsv``."""
    units = unit_rows(root)
    images = native_images(root, sorted({image for image, _, _ in units}))
    w = world(root, images, images_dir)
    spelled = namespaces(root, w)
    listing = []
    for image, source, _ in units:
        if image not in spelled:
            continue
        folder = out / flat(image)
        wrapper = folder / source.removeprefix("src/").replace("/", "+")
        write_if_changed(
            wrapper,
            f"/* Generated by tools/build/native.py: one unit of {image}. */\n"
            f'#include "prefix.h"\n#include "{(root / source).as_posix()}"\n',
        )
        listing.append(
            f"{wrapper.as_posix()}\t{(root / source).parent.as_posix()}\t{image}\n"
        )
    by_image: dict[str, list[str]] = defaultdict(list)
    for image, source, _ in units:
        by_image[image].append(source)
    for image in images:
        text, _ = data_text(root, w, image, by_image[image], spelled[image])
        unit = out / flat(image) / "data.c"
        write_if_changed(unit, text)
        listing.append(
            f"{unit.as_posix()}\t{(root / by_image[image][0]).parent.as_posix()}\t{image}\n"
        )
        lines = [f"#define {n} {s}\n" for n, s in sorted(spelled[image].items())]
        write_if_changed(
            out / flat(image) / "prefix.h",
            f"/* Generated by tools/build/native.py: the native names of {image}. */\n"
            + "".join(lines),
        )
    write_if_changed(out / "stub_platform.c", stub_text(root, images))
    write_if_changed(out / "sources.tsv", "".join(listing))
    return 0


def stub_text(root: Path, images: list[str]) -> str:
    """Return the stub platform: an empty function per PsyQ symbol the native images link, and ``main``."""
    names = set()
    for line in (
        (root / "config" / "sdk_units.jsonl").read_text(encoding="utf-8").splitlines()
    ):
        row = json.loads(line) if line.strip() else {}
        name = str(row.get("symbol") or "")
        if (
            row.get("id", "").split("@")[0] in images
            and name.isidentifier()
            and name not in HOSTED
        ):
            names.add(name)
    return "\n".join(
        [
            "/* Generated by tools/build/native.py from config/sdk_units.jsonl: the stub platform. Each",
            " * PsyQ function the images link is an empty definition with no parameters, so this file",
            " * includes no SDK header and never runs: `main` returns at once. A port links `native_game`",
            " * with its own platform instead; the host C library supplies the ISO C functions. */",
            "",
            *(f"void {n}(void);\nvoid {n}(void) {{}}" for n in sorted(names)),
            "",
            "int main(void) {",
            "    return 0;",
            "}",
            "",
        ]
    )


def symbol_kinds(tables: dict[str, list[Entry]]) -> dict[str, str]:
    """Return ``func`` or ``data`` for each name of the tables."""
    kinds: dict[str, str] = {}
    for rows in tables.values():
        for e in rows:
            if e.type == "func" or kinds.get(e.name) == "func":
                kinds[e.name] = "func"
            else:
                kinds.setdefault(e.name, "data")
    return kinds


def kind_of(name: str, kinds: dict[str, str], sdk: set[str]) -> str:
    if ADDRESS_FUNC.match(name) or name in sdk:
        return "functions"
    if ADDRESS_DATA.match(name):
        return "data"
    return {"func": "functions", "data": "data"}.get(kinds.get(name, ""), "unknown")


def failed_units(log: str) -> dict[str, str]:
    """Return the first compiler error of each object a ``ninja -k 0`` log shows FAILED."""
    failed: dict[str, str] = {}
    current = None
    for line in log.splitlines():
        if m := FAILED.match(line):
            current = m[1]
            failed[current] = ""
        elif current and not failed[current] and (m := ERROR.match(line)):
            failed[current] = m[2]
        elif line.startswith("[") or line.startswith("ninja:"):
            current = None
    return failed


def read_symbols(nm: str, objects: list[str]) -> dict[str, tuple[set[str], set[str]]]:
    """Return each object's (defined, undefined) external names from ``nm -P -g``."""
    out = {}
    for obj in objects:
        text = subprocess.run(
            [nm, "-P", "-g", obj], capture_output=True, text=True, check=True
        ).stdout
        defined, undefined = set(), set()
        for line in text.splitlines():
            parts = line.split()
            if len(parts) < 2:
                continue
            name = parts[0].removeprefix("_") if sys.platform == "darwin" else parts[0]
            (defined if parts[1] in DEFINED_TYPES else undefined).add(name)
        out[obj] = (defined, undefined)
    return out


def owner_of(
    symbol: str, image: str, resolve: dict[str, dict[str, str]]
) -> tuple[str, str]:
    """Return ``(name, owning image)`` of a native symbol referenced from ``image``."""
    name, sep, suffix = symbol.rpartition(SEPARATOR)
    if sep:
        for candidate in resolve:
            if slug(candidate) == suffix:
                return name, candidate
    return symbol, resolve.get(image, {}).get(symbol, image)


def scoreboard(
    root: Path,
    sources: list[tuple[str, str, str]],
    objects: dict[str, str],
    failed: dict[str, str],
    symbols: dict[str, tuple[set[str], set[str]]],
    stub: set[str],
) -> dict[str, object]:
    """Return the report: what blocks the link, counted and grouped by image."""
    images = sorted({image for _, _, image in sources})
    w = world(root, images)
    tables = w.tables
    resolve = {image: owners(root, w, image) for image in images}
    from build.port_manifest import _sdk_names

    sdk = set(_sdk_names(root))
    kinds = symbol_kinds(tables)
    rowed = Counter(e.name for rows in tables.values() for e in rows)
    groups: dict[str, dict[str, list]] = defaultdict(lambda: defaultdict(list))
    for wrapper, error in sorted(failed.items()):
        image = objects.get(wrapper, "")
        groups[image]["compile_errors"].append({"unit": wrapper, "error": error})
    definers: dict[str, list[str]] = defaultdict(list)
    for obj, (defined, _) in symbols.items():
        for name in defined:
            definers[name].append(objects.get(obj, "stub"))
    for name in stub:
        definers[name].append("stub")
    for name, where in sorted(definers.items()):
        if len(where) > 1:
            base, owner = owner_of(name, where[0], resolve)
            groups[owner]["duplicates"].append(
                {"name": name, "images": sorted(where), "rows": rowed[base]}
            )
    undefined: dict[str, str] = {}
    for obj, (_, refs) in symbols.items():
        for name in refs:
            if name not in definers and name not in HOSTED and not RESERVED.match(name):
                undefined.setdefault(name, objects.get(obj, "stub"))
    for name, image in sorted(undefined.items()):
        base, owner = owner_of(name, image, resolve)
        groups[owner]["undefined_" + kind_of(base, kinds, sdk)].append(name)
    keys = (
        "compile_errors",
        "undefined_data",
        "undefined_functions",
        "undefined_unknown",
        "duplicates",
    )
    totals = {k: sum(len(g[k]) for g in groups.values()) for k in keys}
    return {
        "schema": "bof3.native-report/v1",
        "units": len(sources),
        "totals": totals,
        "images": {
            image: {k: g[k] for k in keys if g[k]}
            for image, g in sorted(groups.items())
        },
    }


def report(root: Path, build: Path, nm: str, cmake: str, output: Path) -> int:
    """Build what compiles, read the objects, write the report, try the link, print the counts."""
    out = build / "native"
    sources = [
        tuple(line.split("\t"))
        for line in (out / "sources.tsv").read_text().splitlines()
    ]
    run = subprocess.run(
        [cmake, "--build", str(build), "--target", "native_game", "--", "-k", "0"],
        capture_output=True,
        text=True,
        check=False,
    )
    unit_of = {(Path(w).parent.name, Path(w).name): image for w, _, image in sources}
    objects_list = [str(build / o) for o in (out / "objects.txt").read_text().split()]
    by_object = {
        obj: unit_of.get((Path(obj).parent.name, Path(obj).stem), "")
        for obj in objects_list
    }
    failed = {
        str(build / rel): error
        for rel, error in failed_units(run.stdout + run.stderr).items()
    }
    good = [o for o in objects_list if o not in failed and Path(o).is_file()]
    stub_objs = [str(build / o) for o in (out / "stub-objects.txt").read_text().split()]
    symbols = read_symbols(nm, good)
    stub = (
        set().union(*(d for d, _ in read_symbols(nm, stub_objs).values()))
        if stub_objs
        else set()
    )
    result = scoreboard(root, sources, by_object, failed, symbols, stub)
    link = subprocess.run(
        [cmake, "--build", str(build), "--target", "native"],
        capture_output=True,
        text=True,
        check=False,
    )
    result["link"] = "ok" if link.returncode == 0 and not failed else "failed"
    write_if_changed(output, json.dumps(result, indent=1, sort_keys=True) + "\n")
    totals = result["totals"]
    print(
        "native: "
        + ", ".join(f"{v} {k.replace('_', ' ')}" for k, v in totals.items())
        + f"; link {result['link']} ({output})"
    )
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    verbs = parser.add_subparsers(dest="verb", required=True)
    sub = verbs.add_parser("emit")
    sub.add_argument("--output-dir", type=Path, required=True)
    sub.add_argument(
        "--images-dir", type=Path, help="the emit_images headers (FUNC rows)"
    )
    sub = verbs.add_parser("report")
    sub.add_argument("--build-dir", type=Path, required=True)
    sub.add_argument("--nm", default="nm")
    sub.add_argument("--cmake", default="cmake")
    sub.add_argument("--output", type=Path)
    args = parser.parse_args()
    root = repo_layout().root
    if args.verb == "emit":
        return emit(root, args.output_dir.resolve(), args.images_dir)
    build = args.build_dir.resolve()
    return report(
        root, build, args.nm, args.cmake, args.output or build / "native-report.json"
    )


if __name__ == "__main__":
    raise SystemExit(main())
