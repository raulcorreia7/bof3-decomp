#!/usr/bin/env python3
"""Verify that every host interior alias in include/match/match.h lands at its retail byte offset.

Each object-like ``#define ALIAS EXPR`` in the ``!TARGET_PSX`` half of ``include/match/match.h``
maps a retail alias symbol onto a member or element of its owning object. This check compiles a
small 32-bit MIPS probe with Clang under ``-DTARGET_PSX=0 -O2 -S`` that computes
``(const char*)&ALIAS - (const char*)&OWNER`` (or ``(const char*)ALIAS`` for pointer-valued
macros) and verifies that the constant-folded offset equals ``alias_addr - owner_addr`` from
``config/symbols``.

Usage: python3 tools/checks/alias_offsets.py
"""

from __future__ import annotations

import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import NamedTuple

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.paths import ROOT
from bof3.link.symbols import load
from build.emit_units import rows as unit_rows
from build.native import is_fixed_arena_addr, native_images

CLANG = os.environ.get("CHECK_ALIAS_CLANG", "clang")
SKIP_PREFIXES = ("DECOMP_", "FAKE_", "AVOID_", "USE_", "TARGET_", "MATCH")
MACRO_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)([ \t]+)(.+)$", re.M)
ADDR_NAME_RE = re.compile(r"^(?:[A-Z0-9]+_)?D_([0-9A-F]{8})(?:_\w+)?$")
IDENT_RE = re.compile(r"\b[A-Za-z_]\w*\b")
PTR_CAST_RE = re.compile(r"^\([A-Za-z_][\w\s]*(?:\(\s*\*\s*\)\s*\[[^\]]*\]|\*)\)")
PAD_MEMBER_RE = re.compile(r"(?:\.|->)pad_\w+")


class AliasSpec(NamedTuple):
    name: str
    addr: int
    owner: str
    owner_addr: int
    expr: str


def _symbol_addresses(root: Path) -> dict[str, int]:
    tables = load(root)
    addr_of: dict[str, int] = {}
    for img in ("exe/slus_004_22", "emi/etc/game/00"):
        for e in tables.get(img, ()):
            addr_of.setdefault(e.name, e.addr)
    for rows in tables.values():
        for e in rows:
            addr_of.setdefault(e.name, e.addr)
    return addr_of


def _unwrap_parens(expr: str) -> str:
    s = expr.strip()
    while s.startswith("(") and s.endswith(")"):
        depth, wrapped = 0, True
        for ch in s[:-1]:
            depth += (ch == "(") - (ch == ")")
            if depth == 0:
                wrapped = False
                break
        if not wrapped:
            break
        s = s[1:-1].strip()
    return s


def _is_pointer_expr(expr: str) -> bool:
    inner = _unwrap_parens(expr)
    return (
        inner.startswith("&")
        or (" + " in inner and not inner.startswith("*"))
        or bool(PTR_CAST_RE.match(inner))
    )


def parse_aliases(match_h_text: str, addr_of: dict[str, int]) -> list[AliasSpec]:
    """Extract every interior alias macro from the ``!TARGET_PSX`` half of ``match.h``."""
    marker = "#if defined(TARGET_PSX) && TARGET_PSX"
    start = match_h_text.find(marker)
    if start < 0:
        raise ValueError("match.h: TARGET_PSX guard not found")
    # Locate the matching top-level #else for TARGET_PSX.
    depth = 0
    else_pos = -1
    for m in re.finditer(
        r"^[ \t]*#[ \t]*(if\w*|else|endif)\b", match_h_text[start:], re.M
    ):
        tok = m[1]
        if tok.startswith("if"):
            depth += 1
        elif tok == "endif":
            depth -= 1
            if depth == 0:
                break
        elif tok == "else" and depth == 1:
            else_pos = start + m.end()
            break
    if else_pos < 0:
        raise ValueError("match.h: !TARGET_PSX #else branch not found")
    block = match_h_text[else_pos:]
    aliases: list[AliasSpec] = []
    for m in MACRO_RE.finditer(block):
        name, expr = m[1], m[3].strip()
        if name.startswith(SKIP_PREFIXES):
            continue
        # Strip trailing C comment on the same line if present.
        expr = re.sub(r"/\*.*?\*/\s*$", "", expr).strip()
        owners = [
            ident
            for ident in IDENT_RE.findall(expr)
            if ident in addr_of and ident != name
        ]
        if not owners:
            continue
        owner = owners[0]
        if name in addr_of:
            addr = addr_of[name]
        elif am := ADDR_NAME_RE.match(name):
            addr = int(am[1], 16)
        else:
            continue
        aliases.append(AliasSpec(name, addr, owner, addr_of[owner], expr))
    return aliases


def _parse_mips_imm(body: str) -> int | None:
    if m := re.search(
        r"lui\s+\$(\d+),\s*(\d+)\s*\n\s*(?:jr[^\n]*\n\s*)?(ori|addiu)\s+\$2,\s*\$\1,\s*(-?\d+)",
        body,
    ):
        hi, op, lo = int(m[2]), m[3], int(m[4])
        return (hi << 16) | lo if op == "ori" else (hi << 16) + lo
    if m := re.search(r"addiu\s+\$2,\s*\$zero,\s*(-?\d+)", body):
        return int(m[1])
    if m := re.search(r"ori\s+\$2,\s*\$zero,\s*(\d+)", body):
        return int(m[1])
    if m := re.search(r"lui\s+\$2,\s*(\d+)", body):
        return int(m[1]) << 16
    if re.search(r"move\s+\$2,\s*\$zero", body):
        return 0
    return None


def check_aliases(
    root: Path,
    aliases: list[AliasSpec],
    extra_defines: list[str] = (),  # type: ignore[assignment]
) -> list[str]:
    """Compile the 32-bit offset probe and return one error string per mismatch."""
    lines = [
        '#include "engine/slus/slus.h"',
        '#include "engine/game/00/data.h"',
        "extern u8 g_BattleEventSlots[8][0x24];",
        "extern u8 g_SaveCardDirectory[0x168];",
        *extra_defines,
    ]
    for i, spec in enumerate(aliases):
        rhs = (
            f"(const char*)({spec.name})"
            if _is_pointer_expr(spec.expr)
            else f"(const char*)&({spec.name})"
        )
        lines.append(
            f"long alias_off_{i}(void) {{ return {rhs} - (const char*)&({spec.owner}); }}"
        )
    with tempfile.NamedTemporaryFile(
        "w", suffix=".c", encoding="utf-8", delete=False
    ) as tf:
        tf.write("\n".join(lines) + "\n")
        cpath = Path(tf.name)
    try:
        run = subprocess.run(
            [
                CLANG,
                "--target=mipsel-unknown-elf",
                "-DLANGUAGE_C",
                "-DTARGET_PSX=0",
                "-Wno-everything",
                "-O2",
                "-S",
                "-o",
                "-",
                f"-I{root / 'include'}",
                f"-I{root / 'src'}",
                "-isystem",
                str(root / "include" / "psyq"),
                str(cpath),
            ],
            capture_output=True,
            text=True,
            check=False,
        )
    finally:
        cpath.unlink(missing_ok=True)
    if run.returncode != 0:
        return [f"alias-offsets: probe compile failed:\n{run.stderr.strip()}"]
    asm = run.stdout
    errors: list[str] = []
    for i, spec in enumerate(aliases):
        m = re.search(rf"alias_off_{i}:[^\n]*\n(.*?)\.end\s+alias_off_{i}", asm, re.S)
        if not m:
            errors.append(f"{spec.name}: missing probe function in asm")
            continue
        actual = _parse_mips_imm(m[1])
        expected = spec.addr - spec.owner_addr
        if actual is None:
            errors.append(
                f"{spec.name} ({spec.expr}): offset from {spec.owner} did not fold to a constant"
            )
        elif actual != expected:
            errors.append(
                f"{spec.name} ({spec.expr}): offset from {spec.owner} is 0x{actual:X}, "
                f"expected 0x{expected:X} (0x{spec.addr:08X} - 0x{spec.owner_addr:08X})"
            )
    return errors


def check_no_standalone_arena_globals(root: Path) -> list[str]:
    """Fail if any native image has a non-alias data row inside a fixed PS1 scratchpad/DMA arena."""
    tables = load(root)
    images = native_images(root, sorted({img for img, _, _ in unit_rows(root)}))
    errors: list[str] = []
    for image in images:
        for e in sorted(tables.get(image, ()), key=lambda e: e.addr):
            if e.alias or e.field or e.type == "func":
                continue
            if is_fixed_arena_addr(e.addr):
                errors.append(
                    f"{image} {e.name} (0x{e.addr:08X}): fixed PS1 arena symbol must have "
                    "alias = true and route through PSX_ADDR via MEM/MEM_PTR on host"
                )
    return errors


def check_no_pad_alias_macros(root: Path) -> list[str]:
    """Fail if any #define in include/ aliases a struct pad_* member (e.g. &obj.pad_2F)."""
    errors: list[str] = []
    inc = root / "include"
    if not inc.is_dir():
        return errors
    for path in sorted(inc.rglob("*.h")):
        text = path.read_text(encoding="utf-8", errors="replace")
        for lineno, line in enumerate(text.splitlines(), 1):
            m = MACRO_RE.match(line)
            if not m:
                continue
            name, body = m[1], re.sub(r"/\*.*?\*/", "", m[3])
            if pm := PAD_MEMBER_RE.search(body):
                rel = path.relative_to(root).as_posix()
                errors.append(
                    f"{rel}:{lineno}: macro {name} references padding field '{pm[0]}' "
                    "(recover a properly sized typed field instead of aliasing pad_*)"
                )
    return errors


def main() -> int:
    match_h_path = ROOT / "include" / "match" / "match.h"
    if not match_h_path.is_file():
        print("alias-offsets: no include/match/match.h")
        return 0
    addr_of = _symbol_addresses(ROOT)
    match_h = match_h_path.read_text(encoding="utf-8")
    aliases = parse_aliases(match_h, addr_of)
    errors = check_aliases(ROOT, aliases) if aliases else []
    errors.extend(check_no_standalone_arena_globals(ROOT))
    errors.extend(check_no_pad_alias_macros(ROOT))
    if errors:
        for err in errors:
            print(f"alias-offsets: {err}", file=sys.stderr)
        print(
            f"alias-offsets: {len(errors)} error(s) across {len(aliases)} interior aliases",
            file=sys.stderr,
        )
        return 1
    print(
        f"alias-offsets: all {len(aliases)} interior aliases match retail offsets, "
        "0 fixed-arena standalone globals, 0 pad_* alias macros"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
