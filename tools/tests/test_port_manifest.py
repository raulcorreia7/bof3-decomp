"""Tests for tools/build/port_manifest.py boss imports, multi-line formatting, and module_id export."""

from __future__ import annotations

import json
from pathlib import Path

from bof3.core.io import repo_layout
from build.port_manifest import (
    DEFAULT_OUTPUT,
    _boss_overlay_imports,
    build_manifest,
    format_manifest,
)

ROOT = Path(repo_layout().root)


def test_boss_overlay_imports_extracts_and_sorts_refs(tmp_path: Path) -> None:
    unit = tmp_path / "src/battle_03.c"
    unit.parent.mkdir(parents=True)
    unit.write_text(
        "Callback t[] = { func_800C18FC, func_800C1804, func_800C18FC, func_800C9999 };\n"
    )
    providers = {
        0x800C1804: ["emi/boss/boss002/16", "emi/boss/boss008/16"],
        0x800C18FC: ["emi/boss/boss004/13", "emi/boss/boss037/16"],
    }

    got = _boss_overlay_imports(
        tmp_path, {"units": [{"file": "src/battle_03.c"}]}, providers
    )
    assert got == [
        [0x800C1804, "func_800C1804", ["emi/boss/boss002/16", "emi/boss/boss008/16"]],
        [0x800C18FC, "func_800C18FC", ["emi/boss/boss004/13", "emi/boss/boss037/16"]],
    ]


def test_checked_in_manifest_battle_boss_imports_and_compat() -> None:
    manifest = json.loads((ROOT / "exports/port_manifest.json").read_text())
    by_id = {img["id"]: img for img in manifest["images"]}
    boss_func_addrs = {
        img["id"]: {addr for addr, _, _ in img["funcs"]}
        for img in manifest["images"]
        if img["id"].startswith("emi/boss/")
    }

    for battle_id, min_count in (
        ("emi/battle/battle/03", 40),
        ("emi/battle/battle/15", 48),
    ):
        imports = by_id[battle_id]["imports"]
        assert len(imports) >= min_count
        keys = [(row[0], row[1]) for row in imports]
        assert keys == sorted(keys)
        by_name = {row[1]: row for row in imports}
        assert "func_800C18FC" in by_name
        for row in imports:
            assert len(row) == 3
            addr, name, providers = row
            assert isinstance(addr, int)
            assert isinstance(name, str)
            assert isinstance(providers, list) and providers
            assert providers == sorted(set(providers))
            for prov in providers:
                assert prov.startswith("emi/boss/")
                assert addr in boss_func_addrs[prov]

    # Backward compatibility: every image's imports rows expose (int addr, str name)
    # at indices 0 and 1, and non-battle images keep 2-element [addr, name] rows.
    for img in manifest["images"]:
        for row in img["imports"]:
            assert isinstance(row[0], int)
            assert isinstance(row[1], str)
            if img["id"] not in ("emi/battle/battle/03", "emi/battle/battle/15"):
                assert len(row) == 2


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
