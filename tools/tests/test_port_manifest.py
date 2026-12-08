"""Tests for tools/build/port_manifest.py multi-line formatting and module_id export."""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

from build.port_manifest import (  # noqa: E402
    DEFAULT_OUTPUT,
    build_manifest,
    format_manifest,
)


def test_format_manifest_is_multiline_deterministic_and_roundtrips() -> None:
    sample = {
        "schema": 1,
        "sdk_names": ["DrawPrim", "SetSprt"],
        "aliases": {"0x80146888": {"symbol": "g_Actors", "addr": 0x80146888}},
        "code_trampolines": {"0x801D2F9C": ["emi/etc/start/08"]},
        "grown_globals": {"g_Actors": {"type": "Actor[34]", "size": 34 * 0x98}},
        "images": [
            {
                "id": "emi/world00/area000/13",
                "disc_id": "BIN/WORLD00/AREA000.EMI#13",
                "load": 0x801F2C00,
                "module_id": 52,
                "code": [0x801F2C00, 0x801F3000],
                "funcs": [[0x801F2C04, 0x20, "Area_DoNothing"]],
                "data": [[0x801F2C00, "g_AreaModuleId", 4]],
                "imports": [[0x80146888, "g_Actors"]],
                "units": ["src/overlays/area/area000/13/overlay_header.c"],
                "subsegments": [[0x801F2C00, ".data", "overlay_header"]],
                "ptr_aliases": [],
            }
        ],
    }
    rendered = format_manifest(sample)
    assert rendered.endswith("\n")
    assert rendered.count("\n") > 15
    assert json.loads(rendered) == sample
    assert format_manifest(json.loads(rendered)) == rendered


def test_committed_manifest_size_multiline_and_module_ids() -> None:
    path = ROOT / DEFAULT_OUTPUT
    raw = path.read_text()
    assert path.stat().st_size < 4 * 1024 * 1024
    assert raw.count("\n") > 1000
    data = json.loads(raw)
    assert format_manifest(data) == raw

    images = data["images"]
    by_id = {img["id"]: img for img in images}
    assert by_id["exe/slus_004_22"]["module_id"] is None

    seen: dict[tuple[int, int], str] = {}
    code_emis = 0
    for img in images:
        mid = img["module_id"]
        if mid is None:
            continue
        assert isinstance(mid, int)
        code_emis += 1
        key = (img["load"], mid)
        assert key not in seen, f"collision on {key}: {seen[key]} vs {img['id']}"
        seen[key] = img["id"]
    assert code_emis >= 405
    assert data == build_manifest(ROOT)
