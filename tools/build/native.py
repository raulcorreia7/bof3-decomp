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

Overlays that load at one address take turns there: that address is a slot. A call by address name
(``func_XXXXXXXX``) to a function of an image the caller does not link against goes through a
dispatcher in the caller's ``data.c``, typed by the caller's own declaration, that asks the slot
runtime ``DIR/slots.c`` for the function at that address in the images now loaded and calls it.
Each image's functions that others call this way are exported by the wrapper of the unit that
defines them (``native_export_ADDR__<image>``), so static functions need no change.
``native_slot_load`` is the EMI load hook; a call no loaded image exports traps with its address,
name, caller and the loaded slots.

``report`` builds the CMake target ``native_game`` with every unit it can compile, reads the
objects with ``nm`` and writes ``DIR/native-report.json``: compile errors, undefined data,
undefined functions, other undefined names and duplicate definitions, counted and grouped by the
image that owns each name. Then it tries the link (the target ``native``) and prints the counts.
"""

from __future__ import annotations

import argparse
import functools
import json
import re
import shutil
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
from build.emit_images import INCLUDE, defined, included_headers, layout_rows
from build.emit_units import rows as unit_rows

SEPARATOR = "__"
ADDRESS_FUNC = re.compile(r"^(?:[A-Z][A-Z0-9]*_)*func_[0-9A-Fa-f]{8}$")
ADDRESS_DATA = re.compile(r"^(?:[A-Z][A-Z0-9]*_)*(?:D|jtbl)_[0-9A-Fa-f]{8}$")
FUNC_ROW = re.compile(r"^FUNC\(0x([0-9A-F]+), 0x[0-9A-F]+, (\w+)\)$", re.MULTILINE)
DEFINED = re.compile(r"^\w[\w \t*]*\bfunc_([0-9A-F]{8})\s*\([^;]*?\)\s*\{", re.M)
CALL = re.compile(r"\bfunc_([0-9A-F]{8})\b")
DATA_REF = re.compile(r"\bD_([0-9A-F]{8})\b")
DATA_DECL = re.compile(
    r"(?:^|[;}])[ \t\n]*extern[ \t]+([^;{}()]*?)\b(D_[0-9A-F]{8})\b[ \t]*(\[[^;{}]*\])?[ \t\n]*;",
    re.M,
)
DATA_DEF = re.compile(
    r"^(?:(?:static|const|volatile)\s+)*"
    r"(?:(?:struct|union|enum)\s+)?([A-Za-z_]\w*(?:\s*\*)*(?:\s+(?:const|volatile))*)\s+"
    r"([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*(?:ALIGNED\([^)]*\)\s*)?(?:=|;)",
    re.M,
)
DATA_CRUMB = re.compile(r"/\*\s*(?:D_|0x)([0-9A-F]{8})\s*\*/\s*$")
DATA_ADDR_NAME = re.compile(
    r"^(?:(?:D|jtbl)_([0-9A-F]{8})(?:_Data)?|(?:s_gap|pad)_([0-9A-F]{8}))$"
)
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
FAILED = re.compile(r"^FAILED: (?:\[code=\d+\] )?(\S+)")
ERROR = re.compile(r"^(\S+?):\d+(?::\d+)?: (?:fatal )?(?:error|Error): (.*)$")
#: Names the host compiler's runtime defines (``__stack_chk_fail``, the PIC offset table).
RESERVED = re.compile(r"^(?:__|_GLOBAL_OFFSET_TABLE_$)")
#: The ISO C library functions PsyQ also links; the host C library defines them.
HOSTED = frozenset(
    "memchr memcpy memmove memset printf puts rand setjmp sprintf strcat strcmp strcpy strlen"
    " strncmp strncpy abort fprintf fputc stderr".split()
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
    root: Path,
    w: World,
    image: str,
    sources: list[str],
    spelled: dict[str, str],
    calls: list[str] = [],  # noqa: B006
    data_exports: list[tuple[int, str]] = [],  # noqa: B006
    routed_data: set[str] = set(),  # noqa: B006
) -> tuple[str, list[str]]:
    """Return an image's generated data unit and the rows it cannot define."""
    spans = c_spans(root, image)
    mine = owners(root, w, image)
    lines, left = [], []
    for e in sorted(w.tables.get(image, ()), key=lambda e: e.addr):
        if (
            e.alias
            or e.field
            or e.type == "func"
            or e.name in routed_data
            or mine.get(e.name) != image
        ):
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
    if calls:
        head += [
            "",
            "/* By-address calls into other images, through the slot runtime (native/slots.c). */",
            "typedef void (*NativeFn)(void);",
            "NativeFn native_slot_find(unsigned long addr, const char* name, const char* caller);",
        ]
    exports = (
        [
            "",
            "/* The data other images access by address (native/slots.c). */",
            *(
                f"const void* const {data_export_name(addr, image)} = (const void*)&{name};"
                for addr, name in data_exports
            ),
        ]
        if data_exports
        else []
    )
    return "\n".join([*head, "", *lines, "", *calls, *exports]) + "\n", left


def emit(root: Path, out: Path, images_dir: Path | None) -> int:
    """Write each image's prefix header, one wrapper per unit and ``sources.tsv``."""
    units = unit_rows(root)
    images = native_images(root, sorted({image for image, _, _ in units}))
    w = world(root, images, images_dir)
    spelled = namespaces(root, w)
    by_image: dict[str, list[str]] = defaultdict(list)
    for image, source, _ in units:
        by_image[image].append(source)
    calls: dict[str, list[str]] = {}
    called: dict[int, set[str]] = defaultdict(set)
    for image in images:
        calls[image], targets = slot_calls(root, w, image, by_image[image])
        for addr, held in targets.items():
            called[addr].update(held)
            spelled[image][f"func_{addr:08X}"] = (
                f"func_{addr:08X}{SEPARATOR}{slug(image)}"
            )
    inventory = data_inventory(root, w, by_image)
    unit_data_macros: dict[tuple[str, str], list[tuple[str, str]]] = {}
    routed_data: dict[str, set[str]] = defaultdict(set)
    exported_data: dict[str, dict[int, tuple[int, str, str | None]]] = defaultdict(dict)
    for image in images:
        macros_by_unit, targets = slot_data(root, w, image, by_image[image], inventory)
        for src, macros in macros_by_unit.items():
            unit_data_macros[(image, src)] = macros
            for name, _ in macros:
                routed_data[image].add(name)
                spelled[image].pop(name, None)
        for target_image, target_addr, size, sym_name, sym_src in targets:
            exported_data[target_image][target_addr] = (size, sym_name, sym_src)
    listing = []
    for image, source, _ in units:
        if image not in spelled:
            continue
        exported = {
            n: a for a, n in w.functions.get(image, ()) if image in called.get(a, ())
        }
        exports = [
            f"const NativeFn {export_name(exported[n], image)} = (NativeFn){n};"
            for n in dict.fromkeys(n for n, _ in defined(root / source, root))
            if n in exported
        ]
        d_exports = [
            f"const void* const {data_export_name(addr, image)} = (const void*)&{sym_name};"
            for addr, (_, sym_name, sym_src) in sorted(
                exported_data.get(image, {}).items()
            )
            if sym_src == source
        ]
        macros = unit_data_macros.get((image, source), [])
        pre_headers = (
            "".join(
                f'#include "{h.as_posix()}"\n'
                for h in included_headers(root / source, root)
            )
            + "\n/* By-address data in other overlay slots (native/slots.c). */\n"
            + "void* native_slot_data(unsigned long addr, const char* name, const char* caller);\n"
            + "".join(f"#define {name} {expr}\n" for name, expr in macros)
            if macros
            else ""
        )
        undefs = "".join(f"#undef {name}\n" for name, _ in macros) if macros else ""
        folder = out / flat(image)
        wrapper = folder / source.removeprefix("src/").replace("/", "+")
        write_if_changed(
            wrapper,
            f"/* Generated by tools/build/native.py: one unit of {image}. */\n"
            f'#include "prefix.h"\n'
            + pre_headers
            + f'#include "{(root / source).as_posix()}"\n'
            + undefs
            + (
                "\n/* The functions other images call by address (native/slots.c). */\n"
                "typedef void (*NativeFn)(void);\n" + "\n".join(exports) + "\n"
                if exports
                else ""
            )
            + (
                "\n/* The data other images access by address (native/slots.c). */\n"
                + "\n".join(d_exports)
                + "\n"
                if d_exports
                else ""
            ),
        )
        listing.append(
            f"{wrapper.as_posix()}\t{(root / source).parent.as_posix()}\t{image}\n"
        )
    for image in images:
        dc_exports = [
            (addr, sym_name)
            for addr, (_, sym_name, sym_src) in sorted(
                exported_data.get(image, {}).items()
            )
            if sym_src is None
        ]
        text, _ = data_text(
            root,
            w,
            image,
            by_image[image],
            spelled[image],
            calls[image],
            dc_exports,
            routed_data[image],
        )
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
    emit_host_sdk(root, out / "psyq", shutil.which("clang"))
    write_if_changed(out / "slots.c", slots_text(w, called, exported_data))
    write_if_changed(out / "stub_platform.c", stub_text(root, images))
    write_if_changed(out / "sources.tsv", "".join(listing))
    return 0


HOST_LONG = (
    (re.compile(r"\bunsigned[ \t]+long\b"), "psx_ulong_t"),
    (re.compile(r"\blong\b"), "psx_long_t"),
    (re.compile(r"\bu_long(\s+tag\b)"), r"O_TAG\1"),
)
RECORD = re.compile(r"typedef\s+(?:struct|union)\s*\w*\s*\{")
#: The barrel the size probe compiles: every SDK record the game can see.
PROBE_INCLUDE = "psx/psyq.h"


def host_sdk_text(text: str) -> str:
    """Return a verbatim SDK header with its 32-bit ``long`` data spelled for a host.

    The PS1 ``long`` is 32 bits; a host's may be 64. Every ``long`` and ``unsigned long`` becomes
    ``psx_long_t``/``psx_ulong_t`` (32-bit), except a primitive's ``tag`` cell, which links the
    ordering table and keeps the ``O_TAG`` seam (``include/types.h``).
    """
    for pattern, spelled in HOST_LONG:
        text = pattern.sub(spelled, text)
    return '#include "psx_host_long.h"\n' + text


def records(text: str) -> dict[str, bool]:
    """Return each typedef'd record of a header and whether it holds a pointer (or a tag cell)."""
    return {
        n: bool(re.search(r"[*(]|\bO_TAG\b", b)) for n, b in record_bodies(text).items()
    }


def record_bodies(text: str) -> dict[str, str]:
    """Return each typedef'd record of a header and its member text, comments removed."""
    found = {}
    for match in RECORD.finditer(text):
        depth, i = 1, match.end()
        while depth and i < len(text):
            depth += (text[i] == "{") - (text[i] == "}")
            i += 1
        name = re.match(r"\s*(\w+)\s*;", text[i:])
        if name:
            found[name[1]] = COMMENT.sub(" ", text[match.end() : i])
    return found


def ps1_sizes(
    root: Path, names: list[str], clang: str | None, scratch: Path
) -> dict[str, int]:
    """Return the PS1 size of each type the SDK barrel declares (Clang for mipsel); empty without Clang."""
    if not clang or not names:
        return {}
    from bof3.symbols.sizes import FLAGS

    scratch.mkdir(parents=True, exist_ok=True)
    probe = scratch / "sdk_sizes.c"
    lines = [
        f'#include "{PROBE_INCLUDE}"',
        "typedef struct { int probe_; } ProbeSink_;",
    ]
    lines += [
        f"static ProbeSink_ probe_{k} = (char (*)[sizeof({n})])0;"
        for k, n in enumerate(names)
    ]
    probe.write_text("\n".join(lines) + "\n", encoding="utf-8")
    run = subprocess.run(
        [clang, *FLAGS, str(probe)],
        cwd=root,
        capture_output=True,
        text=True,
        check=False,
    )
    sizes = {}
    for m in re.finditer(r":(\d+):\d+: error: .*?'char \(\*\)\[(\d+)\]'", run.stderr):
        line = int(m[1]) - 3
        if 0 <= line < len(names):
            sizes[names[line]] = int(m[2])
    return sizes


def emit_host_sdk(root: Path, out: Path, clang: str | None) -> None:
    """Write the host SDK headers: each verbatim header through ``host_sdk_text``, with size checks.

    Each record without pointers is asserted to keep its PS1 size on the host.
    """
    sdk = root / "include" / "psyq"
    headers = sorted(p for p in sdk.rglob("*.h"))
    texts = {p: host_sdk_text(p.read_text(encoding="latin-1")) for p in headers}
    flat_records = {p: records(t) for p, t in texts.items()}
    bodies = {n: b for t in texts.values() for n, b in record_bodies(t).items()}
    held = {n for found in flat_records.values() for n, ptr in found.items() if ptr}
    while True:  # a record that holds a record with pointers holds pointers
        grown = {
            n
            for n, b in bodies.items()
            if n not in held and any(re.search(rf"\b{h}\b", b) for h in held)
        }
        if not grown:
            break
        held |= grown
    flat_records = {
        p: {n: n in held for n in found} for p, found in flat_records.items()
    }
    plain = sorted(
        {n for found in flat_records.values() for n, ptr in found.items() if not ptr}
    )
    sizes = ps1_sizes(root, plain, clang, out / "probe")
    for path, text in texts.items():
        checks = [
            f"typedef char psx_host_size_{n}[(sizeof({n}) == {sizes[n]}) ? 1 : -1];"
            for n, ptr in flat_records[path].items()
            if not ptr and n in sizes
        ]
        if checks:
            end = text.rfind("#endif")
            text = (
                text[:end]
                + "/* The PS1 size of each record without pointers. */\n"
                + "\n".join(checks)
                + "\n"
                + text[end:]
            )
        target = out / path.relative_to(sdk)
        target.parent.mkdir(parents=True, exist_ok=True)
        if not target.is_file() or target.read_text(encoding="latin-1") != text:
            target.write_text(text, encoding="latin-1")
    write_if_changed(
        out / "psx_host_long.h",
        "/* Generated by tools/build/native.py: the SDK's 32-bit long on a host. */\n"
        "#ifndef PSX_HOST_LONG_H\n#define PSX_HOST_LONG_H\n"
        "typedef int psx_long_t;\ntypedef unsigned int psx_ulong_t;\n"
        "typedef char psx_host_long_is_32_bits[(sizeof(psx_long_t) == 4) ? 1 : -1];\n"
        "#ifndef O_TAG\n#include <stdint.h>\ntypedef uintptr_t O_TAG;\n#define O_TAG O_TAG\n#endif\n"
        "#endif\n",
    )


def export_name(addr: int, image: str) -> str:
    """Return the name of the object that holds an image's function at an address for the slots."""
    return f"native_export_{addr:08X}{SEPARATOR}{slug(image)}"


def data_export_name(addr: int, image: str) -> str:
    """Return the name of the object that holds an image's data pointer at an address for the slots."""
    return f"native_data_export_{addr:08X}{SEPARATOR}{slug(image)}"


def included(root: Path, sources: list[str]) -> list[Path]:
    """Return the units and every file they include, transitively, in first-include order."""
    seen: dict[Path, None] = {}
    todo = [(root / s).resolve() for s in sources]
    while todo:
        path = todo.pop(0)
        if path in seen or not path.is_file():
            continue
        seen[path] = None
        for name in INCLUDE.findall(_text(path)):
            for folder in (path.parent, root / "src", root / "include"):
                if (folder / name).is_file():
                    todo.append((folder / name).resolve())
                    break
    return list(seen)


DECLARATION = re.compile(
    r"(?:^|[;}])[ \t\n]*(?:extern[ \t]+)?([\w \t*]*?)\b(func_[0-9A-F]{8})[ \t]*\(([^;{}]*)\)[ \t\n]*;",
    re.M,
)


def prototypes(text: str) -> dict[str, tuple[str, list[str]]]:
    """Return the return type and parameters of the first declaration of each address name in ``text``."""
    found: dict[str, tuple[str, list[str]]] = {}
    for match in DECLARATION.finditer(text):
        if match[2] in found:
            continue
        params, depth, start, raw = [], 0, 0, match[3]
        for i, ch in enumerate(raw + ","):
            depth += (ch == "(") - (ch == ")")
            if ch == "," and depth == 0:
                params.append(" ".join(raw[start:i].split()))
                start = i + 1
        ret = " ".join(match[1].split())
        if ret and ret not in ("return", "else"):
            found[match[2]] = (ret, [] if params in ([""], ["void"]) else params)
    return found


@functools.cache
def _text(path: Path) -> str:
    return COMMENT.sub(" ", path.read_text(errors="replace"))


def named(param: str, index: int) -> str:
    """Return a parameter declaration with its name replaced by ``a<index>`` (added if absent)."""
    name = f"a{index}"
    if "(*" in param:
        return re.sub(r"\(\*\s*\w*\s*\)", f"(*{name})", param, count=1)
    head, bracket, tail = param.partition("[")
    words = re.match(r"^(.*?)(\w+)?\s*$", head)
    assert words is not None
    base, last = words[1], words[2]
    if last and (
        base.strip() and not base.rstrip().endswith(("struct", "union", "enum"))
    ):
        head = base
    return f"{head.rstrip()} {name}{bracket}{tail}"


def dispatcher(name: str, image: str, ret: str, params: list[str]) -> str:
    """Return the definition of a by-address call: it looks the address up in the loaded images."""
    decls = [named(p, i) for i, p in enumerate(params)] or ["void"]
    args = ", ".join(f"a{i}" for i in range(len(params)))
    call = f'((NativeCall_{name}*)native_slot_find(0x{name[5:]}u, "{name}", "{image}"))({args});'
    return "\n".join(
        [
            f"typedef {ret} NativeCall_{name}({', '.join(decls)});",
            f"{ret} {name}({', '.join(decls)}) {{",
            f"    {'' if ret == 'void' else 'return '}{call}",
            "}",
        ]
    )


_HOLDERS: dict[int, dict[int, list[str]]] = {}
_NAMED: dict[tuple[int, str], frozenset[tuple[int, str]]] = {}


def _holders(w: World) -> dict[int, list[str]]:
    if id(w) not in _HOLDERS:
        holders: dict[int, list[str]] = defaultdict(list)
        for other, rows in w.functions.items():
            for addr, _ in rows:
                holders[addr].append(other)
        _HOLDERS[id(w)] = holders
    return _HOLDERS[id(w)]


def _named(w: World, image: str) -> frozenset[tuple[int, str]]:
    if (id(w), image) not in _NAMED:
        _NAMED[(id(w), image)] = frozenset(w.functions.get(image, ()))
    return _NAMED[(id(w), image)]


def slot_calls(
    root: Path, w: World, image: str, sources: list[str]
) -> tuple[list[str], dict[int, list[str]]]:
    """Return an image's dispatchers and, per address, the images that hold a function there.

    A call by address name to a function of another image that the image does not link against
    statically (``owners``) goes through a dispatcher typed by the caller's own declaration.
    """
    lo, hi = w.ranges[image]
    statically = set(link_owners(root, image))
    files = included(root, sources)
    text = "\n".join(_text(p) for p in files)
    used = "\n".join(_text(p) for p in files if p.suffix != ".h")
    declared = prototypes(text)
    holders = _holders(w)
    out, targets = [], {}
    for addr_hex in sorted(set(CALL.findall(used)) - set(DEFINED.findall(used))):
        addr, name = int(addr_hex, 16), f"func_{addr_hex}"
        held = [o for o in holders.get(addr, ()) if o != image]
        if (
            lo <= addr < hi
            or not held
            or any(o in statically and (addr, name) in _named(w, o) for o in held)
        ):
            continue
        proto = declared.get(name)
        if proto is None:
            continue
        out.append(dispatcher(name, image, *proto))
        targets[addr] = held
    return out, targets


def data_declarations(text: str) -> dict[str, tuple[str, bool]]:
    """Return ``(type, is_array)`` of the first ``extern`` declaration of each ``D_XXXXXXXX`` in ``text``."""
    found: dict[str, tuple[str, bool]] = {}
    for match in DATA_DECL.finditer(text):
        if match[2] in found:
            continue
        ty = " ".join(match[1].split())
        if ty:
            found[match[2]] = (ty, bool(match[3]))
    return found


def data_macro(name: str, image: str, ty: str, is_array: bool) -> str:
    """Return the host expression for a by-address data access routed through ``native_slot_data``."""
    call = f'native_slot_data(0x{name[2:]}u, "{name}", "{image}")'
    return f"(({ty}*){call})" if is_array else f"(*({ty}*){call})"


def _static_init_data_refs(text: str) -> set[str]:
    """Return ``D_XXXXXXXX`` names referenced at file scope or inside a file-scope initializer."""
    refs: set[str] = set()
    depth = 0
    in_init = False
    in_func = False
    for m in re.finditer(r"(\bD_[0-9A-F]{8}\b|[={};])", text):
        tok = m[1]
        if tok == "=":
            if depth == 0:
                in_init = True
        elif tok == ";":
            if depth == 0:
                in_init = False
        elif tok == "{":
            if depth == 0:
                in_func = not in_init
            depth += 1
        elif tok == "}":
            depth = max(0, depth - 1)
            if depth == 0:
                in_func = False
        elif not in_func:
            refs.add(tok)
    return refs


def _c_data_definitions(
    path: Path, table_by_name: dict[str, tuple[int, int]]
) -> list[tuple[int, int, str]]:
    """Return ``(addr, size, name)`` for data objects a C file defines whose address is known."""
    if not path.is_file():
        return []
    raw = path.read_text(errors="replace")
    found: list[tuple[int, int, str]] = []
    seen_addrs: set[int] = set()
    for m in DATA_DEF.finditer(raw):
        ty, name, arr = m[1].strip(), m[2], m[3]
        if ty in ("return", "extern", "typedef", "goto", "else", "case"):
            continue
        addr: int | None = None
        size = 0
        if name in table_by_name:
            addr, size = table_by_name[name]
        elif am := DATA_ADDR_NAME.match(name):
            addr = int(am[1] or am[2], 16)
        else:
            pos = m.start()
            for _ in range(2):
                prev_nl = raw.rfind("\n", 0, pos)
                if prev_nl < 0:
                    break
                prev_prev = raw.rfind("\n", 0, prev_nl)
                line = raw[prev_prev + 1 : prev_nl].strip()
                if cm := DATA_CRUMB.match(line):
                    addr = int(cm[1], 16)
                    break
                pos = prev_nl
        if addr is None:
            continue
        if not size:
            base_ty = ty.replace("const", "").replace("volatile", "").strip()
            width = 4 if base_ty.endswith("*") else SCALAR_SIZES.get(base_ty)
            if width is not None:
                dims = re.findall(r"\[([^\]]*)\]", arr)
                total = 1
                for d in dims:
                    d = d.strip()
                    if d.isdigit():
                        total *= int(d)
                    elif d.startswith(("0x", "0X")):
                        try:
                            total *= int(d, 16)
                        except ValueError:
                            total = 0
                    else:
                        total = 0
                if total:
                    size = width * total
        found.append((addr, size, name))
        seen_addrs.add(addr)
    for m in re.finditer(r"\b((?:pad|s_gap)_([0-9A-F]{8}))\s*=", raw):
        addr = int(m[2], 16)
        if addr not in seen_addrs:
            found.append((addr, 1, m[1]))
            seen_addrs.add(addr)
    return found


def data_inventory(
    root: Path, w: World, by_image: dict[str, list[str]]
) -> dict[str, list[tuple[int, int, str, str | None]]]:
    """Return, per non-resident image, its ``(addr, size, name, source_or_None)`` data objects."""
    resident = {r["target"] for r in read_link(root).get("resident", ())}
    out: dict[str, list[tuple[int, int, str, str | None]]] = {}
    for image in w.images:
        if image in resident:
            continue
        lo, hi = w.ranges[image]
        spans = c_spans(root, image)
        mine = owners(root, w, image)
        tbl_map = {
            e.name: (e.addr, e.size)
            for e in w.tables.get(image, ())
            if not e.alias
            and not e.field
            and e.type != "func"
            and lo <= e.addr < hi
            and mine.get(e.name) == image
        }
        entries: dict[int, tuple[int, str, str | None]] = {}
        for src in by_image.get(image, ()):
            for addr, size, name in _c_data_definitions(root / src, tbl_map):
                if lo <= addr < hi:
                    entries[addr] = (size, name, src)
        for e in w.tables.get(image, ()):
            if (
                e.alias
                or e.field
                or e.type == "func"
                or mine.get(e.name) != image
                or not (lo <= e.addr < hi)
                or any(start <= e.addr < end for start, end in spans)
                or e.addr in entries
            ):
                continue
            width = 4 if e.type.endswith("*") else SCALAR_SIZES.get(e.type, 1)
            entries[e.addr] = (max(e.size or width, 1), e.name, None)
        # Fill unsized C struct definitions from the gap to the next defined object or image end.
        ordered = sorted(entries)
        items: list[tuple[int, int, str, str | None]] = []
        for idx, addr in enumerate(ordered):
            size, name, src = entries[addr]
            if not size:
                next_addr = ordered[idx + 1] if idx + 1 < len(ordered) else hi
                size = max(next_addr - addr, 1)
            items.append((addr, size, name, src))
        out[image] = items
    return out


def slot_data(
    root: Path,
    w: World,
    image: str,
    sources: list[str],
    inventory: dict[str, list[tuple[int, int, str, str | None]]],
) -> tuple[
    dict[str, list[tuple[str, str]]],
    list[tuple[str, int, int, str, str | None]],
]:
    """Return per-unit slot-data macros and the target ``(image, addr, size, name, src)`` exports."""
    resident = {r["target"] for r in read_link(root).get("resident", ())}
    lo, hi = w.ranges[image]
    statically = set(link_owners(root, image))
    files = included(root, sources)
    declared = data_declarations("\n".join(_text(p) for p in files))
    own_defs = {n for _, _, n, _ in inventory.get(image, ())}
    by_slot: dict[int, list[tuple[str, int, int, str, str | None]]] = defaultdict(list)
    for other, items in inventory.items():
        if other == image:
            continue
        for a, sz, n, s in items:
            by_slot[a].append((other, a, sz, n, s))
    macros_by_unit: dict[str, list[tuple[str, str]]] = {}
    exports: list[tuple[str, int, int, str, str | None]] = []
    for src in sources:
        txt = _text(root / src)
        static_refs = _static_init_data_refs(txt)
        unit_macros: list[tuple[str, str]] = []
        for addr_hex in sorted(set(DATA_REF.findall(txt))):
            addr, name = int(addr_hex, 16), f"D_{addr_hex}"
            if name in own_defs or name in static_refs:
                continue
            if image not in resident and lo <= addr < hi:
                continue
            decl = declared.get(name)
            if decl is None:
                continue
            exact = by_slot.get(addr, [])
            if any(
                o in statically and n == name and s is not None
                for o, _, _, n, s in exact
            ):
                continue
            hits = list(exact)
            if not hits:
                for other, items in inventory.items():
                    if other == image:
                        continue
                    o_lo, o_hi = w.ranges[other]
                    if not (o_lo <= addr < o_hi):
                        continue
                    for a, sz, n, s in items:
                        if a <= addr < a + sz:
                            hits.append((other, a, sz, n, s))
                            break
            if not hits:
                continue
            unit_macros.append((name, data_macro(name, image, *decl)))
            exports.extend(hits)
        if unit_macros:
            macros_by_unit[src] = unit_macros
    return macros_by_unit, exports


def slots_text(
    w: World,
    called: dict[int, set[str]],
    data_exported: dict[str, dict[int, tuple[int, str, str | None]]] = {},  # noqa: B006
) -> str:
    """Return the slot runtime: per image its exported functions and data, the slots and the lookup.

    A slot is a load address: the images that load there take turns in it, and the resident images
    each hold one of their own. ``native_slot_load`` (the EMI load hook) records which image a slot
    holds; ``native_slot_find`` and ``native_slot_data`` return the export at an address in the
    loaded images and trap with the address, the slots and the caller when none has one.
    """
    resident = {i for i in w.images if i in ("exe/slus_004_22", "emi/etc/game/00")}
    slots = sorted({w.ranges[i][0] for i in w.images})
    lines = [
        "/* Generated by tools/build/native.py from config/symbols: the overlay slots. */",
        "#include <stdio.h>",
        "#include <stdlib.h>",
        "",
        "typedef void (*NativeFn)(void);",
        "typedef struct { unsigned long addr; const NativeFn* fn; } NativeExport;",
        "typedef struct { unsigned long addr, size; const void* const* ptr; } NativeDataExport;",
        "typedef struct { const char* id; int slot; unsigned long lo, hi; const NativeExport* exports; int count; const NativeDataExport* data; int data_count; } NativeImage;",
        "",
    ]
    table = []
    for index, image in enumerate(w.images):
        exports = sorted(
            {a for a, _ in w.functions.get(image, ()) if image in called.get(a, ())}
        )
        lines += [f"extern const NativeFn {export_name(a, image)};" for a in exports]
        if exports:
            lines.append(f"static const NativeExport native_exports_{index}[] = {{")
            lines += [f"    {{0x{a:08X}u, &{export_name(a, image)}}}," for a in exports]
            lines.append("};")
        d_exports = sorted(data_exported.get(image, {}).items())
        lines += [
            f"extern const void* const {data_export_name(a, image)};"
            for a, _ in d_exports
        ]
        if d_exports:
            lines.append(
                f"static const NativeDataExport native_data_exports_{index}[] = {{"
            )
            lines += [
                f"    {{0x{a:08X}u, 0x{sz:X}u, &{data_export_name(a, image)}}},"
                for a, (sz, _, _) in d_exports
            ]
            lines.append("};")
        lo, hi = w.ranges[image]
        table.append(
            f'    {{"{image}", {slots.index(lo)}, 0x{lo:08X}u, 0x{hi:08X}u, '
            + (f"native_exports_{index}, {len(exports)}" if exports else "0, 0")
            + ", "
            + (
                f"native_data_exports_{index}, {len(d_exports)}"
                if d_exports
                else "0, 0"
            )
            + "},"
        )
    current = ", ".join(
        str(
            next(
                (
                    i
                    for i, im in enumerate(w.images)
                    if im in resident and w.ranges[im][0] == s
                ),
                -1,
            )
        )
        for s in slots
    )
    lines += [
        "",
        f"const NativeImage native_images[{len(w.images)}] = {{",
        *table,
        "};",
        f"int native_slot_current[{len(slots)}] = {{{current}}};",
        "",
        "/* The EMI load hook: the image (an index of native_images) now holds its slot. */",
        "void native_slot_load(int image) {",
        "    native_slot_current[native_images[image].slot] = image;",
        "}",
        "",
        "static void native_slot_trap(const char* verb, unsigned long addr, const char* name, const char* caller) {",
        "    int slot;",
        '    fprintf(stderr, "native: %s (0x%08lX) %s by %s: no loaded image exports it; loaded:", name, addr, verb, caller);',
        f"    for (slot = 0; slot < {len(slots)}; slot++) {{",
        "        if (native_slot_current[slot] >= 0) {",
        '            fprintf(stderr, " slot %d=%s", slot, native_images[native_slot_current[slot]].id);',
        "        }",
        "    }",
        "    fputc('\\n', stderr);",
        "    abort();",
        "}",
        "",
        "NativeFn native_slot_find(unsigned long addr, const char* name, const char* caller) {",
        "    int slot, k;",
        f"    for (slot = 0; slot < {len(slots)}; slot++) {{",
        "        const NativeImage* image;",
        "        if (native_slot_current[slot] < 0) {",
        "            continue;",
        "        }",
        "        image = &native_images[native_slot_current[slot]];",
        "        for (k = 0; k < image->count; k++) {",
        "            if (image->exports[k].addr == addr) {",
        "                return *image->exports[k].fn;",
        "            }",
        "        }",
        "    }",
        '    native_slot_trap("called", addr, name, caller);',
        "    return 0;",
        "}",
        "",
        "void* native_slot_data(unsigned long addr, const char* name, const char* caller) {",
        "    int slot, k;",
        f"    for (slot = 0; slot < {len(slots)}; slot++) {{",
        "        const NativeImage* image;",
        "        if (native_slot_current[slot] < 0) {",
        "            continue;",
        "        }",
        "        image = &native_images[native_slot_current[slot]];",
        "        for (k = 0; k < image->data_count; k++) {",
        "            if (image->data[k].addr == addr) {",
        "                return (void*)*image->data[k].ptr;",
        "            }",
        "        }",
        "    }",
        f"    for (slot = 0; slot < {len(slots)}; slot++) {{",
        "        const NativeImage* image;",
        "        if (native_slot_current[slot] < 0) {",
        "            continue;",
        "        }",
        "        image = &native_images[native_slot_current[slot]];",
        "        for (k = 0; k < image->data_count; k++) {",
        "            if (image->data[k].addr <= addr && addr < image->data[k].addr + image->data[k].size) {",
        "                return (unsigned char*)(*image->data[k].ptr) + (addr - image->data[k].addr);",
        "            }",
        "        }",
        "    }",
        '    native_slot_trap("read", addr, name, caller);',
        "    return 0;",
        "}",
        "",
    ]
    return "\n".join(lines)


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
    if name.startswith("native_data_export_"):
        return "data"
    if ADDRESS_FUNC.match(name) or name in sdk or name.startswith("native_export_"):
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
    for obj, (held, _) in symbols.items():
        for name in held:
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
        [
            cmake,
            "--build",
            str(build),
            "--target",
            "native_game",
            "native_slots",
            "--",
            "-k",
            "0",
        ],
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
