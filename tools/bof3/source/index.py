"""The function index: one record per function of every linked image."""

from __future__ import annotations

import bisect
import gzip
import hashlib
import io
import json
import re
import struct
import subprocess
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path

from bof3.core.io import write_atomic
from bof3.errors import MissingInputError, UnknownFunctionError
from bof3.source.ctext import read

CACHE = "build/func_index.v3.json.gz"
OBJDUMP = "bin/internal/binutils/objdump"
_SECTION = re.compile(
    r"^ (\.text\S*)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+\.o)\s*$", re.M
)
_INCLUDE_ASM = re.compile(r"^\s*INCLUDE_ASM\(\s*(\w+)\s*\)", re.M)


@dataclass(frozen=True, slots=True)
class Func:
    """One function. ``status`` is ``C`` (lifted), ``ASM`` (still assembly) or ``LIB`` (SDK)."""

    image: str
    name: str
    addr: int
    size: int
    words: tuple[int, ...]
    sha1: str
    status: str
    src: str | None  # the C file, for a lifted function or an INCLUDE_ASM stub

    @property
    def ref(self) -> str:
        return f"{self.image}@0x{self.addr:08X}"


def _objdump(root: Path, *args: str) -> list[str]:
    result = subprocess.run(
        [str(root / OBJDUMP), *args], capture_output=True, text=True, check=True
    )
    return result.stdout.splitlines()


def function_symbols(lines: list[str]) -> list[tuple[str, int, int]]:
    """Include absolute function symbols only when a section-backed fallback proves their span."""
    functions, fallback_spans, absolute = [], set(), []
    for line in lines:
        fields = line.split()
        if len(fields) < 5:
            continue
        section, size, name = fields[-3:]
        if "F" in fields[1:-3]:
            row = (name, int(fields[0], 16), int(size, 16))
            if section.startswith("."):
                functions.append(row)
            elif section == "*ABS*":
                absolute.append(row)
        elif section.startswith(".") and name.endswith(".NON_MATCHING"):
            fallback_spans.add(
                (name.removesuffix(".NON_MATCHING"), int(fields[0], 16), int(size, 16))
            )
    functions.extend(row for row in absolute if row in fallback_spans)
    return functions


def _one_image(root: Path, elf: Path) -> list[dict]:
    image = elf.stem.replace("+", "/")
    funcs = function_symbols(_objdump(root, "-t", str(elf)))
    if not funcs:
        return []
    words = {}
    # -z disassembles the zero blocks objdump skips; inside a function they are NOP padding.
    for line in _objdump(root, "-z", "-d", str(elf)):
        m = re.match(r"^\s*([0-9a-f]+):\t([0-9a-f]{8}) ", line)
        if m:
            words[int(m.group(1), 16)] = int(m.group(2), 16)
    text = elf.with_suffix(".map").read_text(errors="replace")
    text = text[text.find("Linker script and memory map") :]
    spans = sorted(
        (int(a, 16), int(s, 16), o)
        for _, a, s, o in _SECTION.findall(text)
        if int(s, 16) and int(a, 16)
    )
    starts = [s[0] for s in spans]
    stubs: dict[str, set[str]] = {}
    out = []
    for name, addr, size in funcs:
        ws = [words.get(a, 0xFFFFFFFF) for a in range(addr, addr + size, 4)]
        i = bisect.bisect_right(starts, addr) - 1
        obj = spans[i][2] if i >= 0 and addr < spans[i][0] + spans[i][1] else None
        src = obj[:-2].replace("+", "/") if obj and obj.endswith(".c.o") else None
        if src and src not in stubs:
            try:
                stubs[src] = set(_INCLUDE_ASM.findall(read(root, src)))
            except OSError:
                stubs[src] = set()
        asm = bool(obj and obj.startswith("asm+")) or (
            src is not None and name in stubs[src]
        )
        lib = obj is not None and not asm and src is None
        out.append(
            {
                "name": name,
                "addr": addr,
                "size": size,
                "words": struct.pack(f"<{len(ws)}I", *ws).hex(),
                "status": "LIB" if lib else "ASM" if asm else "C",
                "src": src,
                "image": image,
            }
        )
    return out


def _decode(row: dict) -> Func:
    raw = bytes.fromhex(row["words"])
    words = struct.unpack(f"<{len(raw) // 4}I", raw)
    return Func(
        row["image"],
        row["name"],
        row["addr"],
        row["size"],
        words,
        hashlib.sha1(raw).hexdigest()[:16],
        row["status"],
        row["src"],
    )


def _read_cache(cache: Path) -> dict | None:
    """Return the cached manifest and rows, or ``None`` when the cache is unreadable."""
    try:
        with gzip.open(cache, "rt", encoding="utf-8") as stream:
            payload = json.load(stream)
    except (OSError, ValueError, EOFError):
        return None
    if not isinstance(payload, dict) or "elfs" not in payload or "rows" not in payload:
        return None
    return payload


def _write_cache(cache: Path, payload: dict) -> None:
    """Write the cache atomically; a reader never sees a partial one."""
    buffer = io.BytesIO()
    with io.TextIOWrapper(
        gzip.GzipFile(fileobj=buffer, mode="wb"), encoding="utf-8"
    ) as out:
        json.dump(payload, out, separators=(",", ":"))
    write_atomic(cache, buffer.getvalue())


def load_index(
    root: Path, rebuild: bool = False, statuses: set[str] | None = None
) -> list[Func]:
    """Return every function of every built image, rebuilding a stale cache.

    ``statuses`` keeps only those statuses, decoding just those rows.
    """
    cache = root / CACHE
    elfs = sorted((root / "build/meson").glob("*.elf"))
    if not elfs:
        raise MissingInputError(
            "index: no built images. Run: meson compile -C build/meson"
        )
    stamps = {e.name: e.stat().st_mtime_ns for e in elfs}
    payload = None if rebuild else _read_cache(cache)
    if payload is None or payload["elfs"] != stamps:
        with ThreadPoolExecutor() as pool:
            rows = [
                row
                for part in pool.map(lambda e: _one_image(root, e), elfs)
                for row in part
            ]
        payload = {"elfs": stamps, "rows": rows}
        _write_cache(cache, payload)
    rows = payload["rows"]
    if statuses is None:
        return [_decode(row) for row in rows]
    return [_decode(row) for row in rows if row["status"] in statuses]


def find(funcs: list[Func], spec: str) -> Func:
    """Resolve ``TARGET@NAME`` or ``TARGET@0xADDRESS`` to one function."""
    if "@" not in spec:
        raise UnknownFunctionError(f"{spec}: write TARGET@NAME or TARGET@0xADDRESS")
    image, _, ident = spec.partition("@")
    for f in funcs:
        if f.image == image and (f.name == ident or _same_address(f, ident)):
            return f
    raise UnknownFunctionError(f"not in the index: {spec}")


def _same_address(f: Func, ident: str) -> bool:
    try:
        return f.addr == int(ident, 16)
    except ValueError:
        return False
