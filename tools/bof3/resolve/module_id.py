"""Extract an EMI overlay's leading u32 module id from its first C subsegment."""

from __future__ import annotations

import re
from pathlib import Path

from bof3.resolve.layout import source_stem

_EMI_CONST_CACHE: dict[Path, dict[str, int]] = {}
_FIRST_DATA_DEF = re.compile(
    r"(?:^|\n)(?:(?:static|const|PORT\(\s*const\s*\)|volatile)\s+)*([A-Za-z_]\w*)\s+([A-Za-z_]\w*)(?:\[[^\]]*\])?(?:\s+ALIGNED\(\d+\))?\s*=\s*(\{[^;]*|\S[^;]*);",
    re.S,
)
_AREA_MODULE_ID = re.compile(
    r"^\s*(?:\{\s*)*AREA_MODULE_ID\(\s*(0[xX][0-9A-Fa-f]+|\d+)\s*\)"
)
_LEADING_INT_OR_CONST = re.compile(
    r"^\s*(?:\{\s*)*(0[xX][0-9A-Fa-f]+|\d+|[A-Z][A-Z0-9_]+)[uUlL]*\b"
)
_LEADING_4_BYTES = re.compile(
    r"^\s*\{\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*,\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*,\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*,\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*"
)
_NON_DATA_KEYWORDS = frozenset(
    (
        "return",
        "typedef",
        "enum",
        "struct",
        "union",
        "if",
        "while",
        "for",
        "switch",
        "else",
    )
)


def _emi_constants(root: Path) -> dict[str, int]:
    """Read integer enum and macro constants from ``include/sys/emi.h``."""
    cached = _EMI_CONST_CACHE.get(root)
    if cached is not None:
        return cached
    consts: dict[str, int] = {}
    emi_h = root / "include/sys/emi.h"
    if emi_h.is_file():
        text = emi_h.read_text(errors="replace")
        for m in re.finditer(
            r"\b([A-Z][A-Z0-9_]+)\s*=\s*(0[xX][0-9A-Fa-f]+|\d+)", text
        ):
            consts[m.group(1)] = int(m.group(2), 0)
        for m in re.finditer(
            r"#define\s+([A-Z][A-Z0-9_]+)\s+(0[xX][0-9A-Fa-f]+|\d+)", text
        ):
            consts[m.group(1)] = int(m.group(2), 0)
    _EMI_CONST_CACHE[root] = consts
    return consts


def _parse_init_value(typ: str, init: str, consts: dict[str, int]) -> int | None:
    am = _AREA_MODULE_ID.match(init)
    if am:
        return 52 + int(am.group(1), 0)
    if typ in ("u8", "s8", "char"):
        bm = _LEADING_4_BYTES.match(init)
        if bm:
            b = [int(bm.group(i), 0) & 0xFF for i in range(1, 5)]
            return b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24)
    vm = _LEADING_INT_OR_CONST.match(init)
    if vm:
        tok = vm.group(1)
        if tok in consts:
            return consts[tok]
        if tok[0].isdigit():
            return int(tok, 0)
    return None


def _read_stripped_c(cpath: Path) -> str:
    text = re.sub(r"/\*.*?\*/", "", cpath.read_text(errors="replace"), flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def extract_module_id(
    root: Path,
    src_dir: str,
    rows: list[tuple[int, str, str]],
    base_symbol: str | None = None,
) -> int | None:
    """Extract the leading u32 module id from the image's base symbol (or first C data def)."""
    if not rows:
        return None
    consts = _emi_constants(root)
    if base_symbol is not None:
        accepted = (
            (base_symbol, "s_BMagicModuleId")
            if base_symbol == "g_BMagicModule"
            else (base_symbol,)
        )
        seen: set[Path] = set()
        saw_c_file = False
        for _, kind, name in rows:
            if kind == "bin":
                continue
            cpath = root / f"{source_stem(src_dir, name)}.c"
            if cpath in seen or not cpath.is_file():
                continue
            seen.add(cpath)
            saw_c_file = True
            for m in _FIRST_DATA_DEF.finditer(_read_stripped_c(cpath)):
                typ, sym, init = m.group(1), m.group(2), m.group(3)
                if typ in _NON_DATA_KEYWORDS or sym not in accepted:
                    continue
                val = _parse_init_value(typ, init, consts)
                if val is not None:
                    return val
        if saw_c_file:
            raise ValueError(
                f"module_id: base_symbol {base_symbol!r} not found in {src_dir}"
            )
    _, kind0, name0 = rows[0]
    if kind0 == "bin":
        return None
    cpath = root / f"{source_stem(src_dir, name0)}.c"
    if not cpath.is_file():
        return None
    for m in _FIRST_DATA_DEF.finditer(_read_stripped_c(cpath)):
        typ, _, init = m.group(1), m.group(2), m.group(3)
        if typ in _NON_DATA_KEYWORDS:
            continue
        val = _parse_init_value(typ, init, consts)
        if val is not None:
            return val
    return None
