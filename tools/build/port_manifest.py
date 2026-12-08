#!/usr/bin/env python3
"""Export a self-contained port manifest (``config/port_manifest.json``) from committed config.

Usage: tools/port_manifest.py [--output FILE] [--check]

Describes every non-logo image (``exe/slus_004_22``, ``emi/etc/game/00``, and all EMI overlays)
together with the sorted SDK symbol list so downstream consumers (such as ``bof3-decomp-port``)
read one checked-in JSON file with zero dependency on ``bof3-decomp/tools/`` or ``splat.yaml``.
"""

from __future__ import annotations

import argparse
import bisect
import json
import re
import sys
import tomllib
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.io import repo_layout, write_atomic
from bof3.link.symbols import imported_map, load
from bof3.resolve.layout import read_splat, source_stem
from bof3.resolve.registry import load_target_manifests
from build.emit_images import (
    CODE_TYPES,
    FUNC_NAME,
    FUNCTION_TYPE,
    IMPORTED,
    defined,
    layout_rows,
)

SDK_PROTO = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
SDK_SOURCE = re.compile(r"\bLIB(API|C|C2|CARD|CD|ETC|GPU|GTE|GS|MATH|PRESS|SND|SPU)\b")
DEFAULT_OUTPUT = Path("config/port_manifest.json")


def _subsegments(document: dict) -> list[list[int | str]]:
    """Return ``[vram_start, vram_end, kind, stem]`` spans from a parsed splat document."""
    segments = document.get("segments", [])
    end_rom: int | None = None
    for seg in segments:
        if isinstance(seg, list) and len(seg) == 1:
            end_rom = int(seg[0])

    parsed: list[tuple[int, int, list[tuple[int, str, str]]]] = []
    for seg in segments:
        if not isinstance(seg, dict):
            continue
        if "start" not in seg or "vram" not in seg:
            continue
        subs_raw = seg.get("subsegments") or []
        subs: list[tuple[int, str, str]] = []
        for row in subs_raw:
            if isinstance(row, dict):
                off = int(row["start"])
                kind = str(row.get("type", ""))
                stem = str(row.get("name", "") or "")
            elif isinstance(row, list) and len(row) >= 2:
                off = int(row[0])
                kind = str(row[1])
                stem = str(row[2]) if len(row) > 2 and row[2] is not None else ""
            else:
                continue
            subs.append((off, kind, stem))
        parsed.append((int(seg["start"]), int(seg["vram"]), subs))

    out: list[list[int | str]] = []
    for i, (seg_start, seg_vram, subs) in enumerate(parsed):
        if not subs:
            continue
        seg_end = parsed[i + 1][0] if i + 1 < len(parsed) else end_rom
        if seg_end is None:
            continue
        delta = seg_vram - seg_start
        for j, (off, kind, stem) in enumerate(subs):
            next_off = subs[j + 1][0] if j + 1 < len(subs) else seg_end
            out.append([off + delta, next_off + delta, kind, stem])
    return out


def _image_units(root: Path, document: dict) -> list[dict[str, object]]:
    """Return relative-path unit descriptors for every C source in the layout."""
    src_dir = document["options"]["src_path"]
    seen: set[str] = set()
    for segment in document.get("segments", []):
        subs = segment.get("subsegments") if isinstance(segment, dict) else [segment]
        for row in subs or []:
            if isinstance(row, dict):
                name = row.get("name")
            elif isinstance(row, list) and len(row) >= 3:
                name = row[2]
            else:
                continue
            if name is None or str(name).startswith("."):
                continue
            rel = f"{source_stem(src_dir, str(name))}.c"
            if (root / rel).is_file():
                seen.add(rel)
    return [
        {
            "file": rel,
            "includes": ["src", "include", Path(rel).parent.as_posix()],
            "key": rel,
        }
        for rel in sorted(seen)
    ]


def _sdk_names(root: Path) -> list[str]:
    """Return sorted SDK symbol names from library-units.jsonl, include/psyq, and symbols/*.toml."""
    names: set[str] = set()
    psyq_dir = root / "include" / "psyq"
    if psyq_dir.is_dir():
        for h in psyq_dir.rglob("*.h"):
            names |= set(SDK_PROTO.findall(h.read_text(errors="replace")))
    lib_units = root / "config" / "sdk" / "library-units.jsonl"
    if lib_units.is_file():
        for line in lib_units.read_text().splitlines():
            if not line.strip():
                continue
            row = json.loads(line)
            if row.get("symbol"):
                names.add(str(row["symbol"]))
    for toml_path in sorted((root / "config" / "symbols").glob("*.toml")):
        for table in tomllib.loads(toml_path.read_text()).values():
            if not isinstance(table, dict):
                continue
            for name, row in table.items():
                if isinstance(row, dict) and SDK_SOURCE.search(
                    str(row.get("source", ""))
                ):
                    names.add(name)
    return sorted(names)


def _describe_image(
    root: Path, target: str, manifest, tables: dict
) -> dict[str, object]:
    """Build the manifest dictionary for one image."""
    document = read_splat(root / manifest.splat)[1]
    src_dir = document["options"]["src_path"]
    rows = layout_rows(document)
    own = tables.get(target, ())
    by_name = {e.name: e.addr for e in own}
    starts: dict[int, str] = {}
    hand = tuple(
        (label, None)
        for path in sorted((root / "asm" / target / "hand").glob("*.s"))
        for label in FUNCTION_TYPE.findall(path.read_text(errors="replace"))
    )
    for i, (address, kind, name) in enumerate(rows):
        if kind not in CODE_TYPES:
            continue
        end = next((a for a, _, _ in rows[i + 1 :] if a > address), address)
        if kind == "asm":
            starts[address] = name
            continue
        source = root / f"{source_stem(src_dir, name)}.c"
        for label, crumb in defined(source.resolve(), root) + hand:
            spelled = FUNC_NAME.match(label)
            at = by_name.get(label, int(spelled[1], 16) if spelled else crumb)
            if at is not None and address <= at < end:
                starts[at] = label
    bounds = sorted(set(starts) | {a for a, _, _ in rows})
    funcs = [
        [at, bounds[bisect.bisect_right(bounds, at)] - at, starts[at]]
        for at in sorted(starts)
    ]
    data = [
        [e.addr, e.name, e.size]
        for e in sorted(own, key=lambda e: (e.addr, e.name))
        if e.type != "func"
    ]
    imported = {
        m[1]: int(m[2], 16) for m in IMPORTED.finditer(imported_map(root, target))
    } | {
        e.name: e.addr
        for e in own
        if e.type == "func" and (e.alias or e.name not in starts.values())
    }
    imports = [
        [addr, name]
        for name, addr in sorted(imported.items(), key=lambda kv: (kv[1], kv[0]))
    ]
    return {
        "code": [rows[0][0], rows[-1][0]],
        "data": data,
        "disc_id": manifest.disc_id,
        "funcs": funcs,
        "id": target,
        "imports": imports,
        "load": rows[0][0],
        "subsegments": _subsegments(document),
        "units": _image_units(root, document),
    }


def build_manifest(root: Path) -> dict[str, object]:
    """Build the complete port manifest dictionary."""
    tables = load(root)
    manifests = load_target_manifests(root)
    images = [
        _describe_image(root, target, manifests[target], tables)
        for target in sorted(manifests)
        if target != "exe/logo"
    ]
    # Deduplicate overlay imports that are already present in any image's
    # exported funcs/data or in the resident images' imports.
    known: set[tuple[int, str]] = set()
    for img in images:
        for addr, _, name in img["funcs"]:  # type: ignore[union-attr]
            known.add((addr, name))
        for addr, name, _ in img["data"]:  # type: ignore[union-attr]
            known.add((addr, name))
        if img["id"] in ("exe/slus_004_22", "emi/etc/game/00"):
            for addr, name in img["imports"]:  # type: ignore[union-attr]
                known.add((addr, name))
    for img in images:
        if img["id"] not in ("exe/slus_004_22", "emi/etc/game/00"):
            img["imports"] = [
                pair
                for pair in img["imports"]  # type: ignore[union-attr]
                if (pair[0], pair[1]) not in known
            ]
    return {
        "images": images,
        "sdk_names": _sdk_names(root),
    }


def render_manifest(root: Path) -> str:
    """Serialize the port manifest as compact, deterministic JSON."""
    return (
        json.dumps(build_manifest(root), sort_keys=True, separators=(",", ":")) + "\n"
    )


def main() -> int:
    """Write or verify ``config/port_manifest.json``."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument(
        "--check",
        action="store_true",
        help="fail if the output file differs from the regenerated manifest",
    )
    args = parser.parse_args()
    root = repo_layout().root
    output = args.output if args.output.is_absolute() else root / args.output
    text = render_manifest(root)
    if args.check:
        if not output.is_file() or output.read_text() != text:
            print(
                f"port-manifest: {output.relative_to(root)} is stale; run python3 tools/port_manifest.py",
                file=sys.stderr,
            )
            return 1
        return 0
    write_atomic(output, text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
