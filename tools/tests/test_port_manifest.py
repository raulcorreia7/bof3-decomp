"""Tests for tools/build/port_manifest.py external imports, trampolines, formatting, and module_id export."""

from __future__ import annotations

import json
from pathlib import Path

from bof3.core.io import repo_layout
from build.port_manifest import (
    DEFAULT_OUTPUT,
    _external_func_imports,
    build_manifest,
    format_manifest,
)

ROOT = Path(repo_layout().root)


def test_external_func_imports_extracts_strips_comments_and_sorts_refs(
    tmp_path: Path,
) -> None:
    unit = tmp_path / "src/battle_03.c"
    unit.parent.mkdir(parents=True)
    unit.write_text(
        "/* func_800C1800 breadcrumb should be ignored */\n"
        "// func_800C1808 line comment should be ignored\n"
        "Callback t[] = { func_800C18FC, func_800C1804, func_800C18FC, func_800C9999 };\n"
    )
    providers = {
        0x800C1800: ["emi/boss/boss001/13"],
        0x800C1804: ["emi/boss/boss002/16", "emi/boss/boss008/16"],
        0x800C1808: ["emi/boss/boss002/16"],
        0x800C18FC: ["emi/boss/boss004/13", "emi/boss/boss037/16"],
    }

    got = _external_func_imports(
        tmp_path,
        {
            "id": "emi/battle/battle/03",
            "funcs": [],
            "units": [{"file": "src/battle_03.c"}],
        },
        providers,
    )
    assert got == [
        [0x800C1804, "func_800C1804", ["emi/boss/boss002/16", "emi/boss/boss008/16"]],
        [0x800C18FC, "func_800C18FC", ["emi/boss/boss004/13", "emi/boss/boss037/16"]],
    ]


def test_checked_in_manifest_external_imports_trampolines_and_compat() -> None:
    manifest = json.loads((ROOT / "exports/port_manifest.json").read_text())
    by_id = {img["id"]: img for img in manifest["images"]}
    func_addrs_by_img = {
        img["id"]: {addr for addr, _, _ in img["funcs"]} for img in manifest["images"]
    }

    for target_id, min_count in (
        ("exe/slus_004_22", 16),
        # battle/03 calls 145 functions of other images by address; the 13 battle/15 functions it
        # calls by name since 0aa825f36c are rows of its own table, not address imports.
        ("emi/battle/battle/03", 145),
        ("emi/battle/battle/15", 80),
    ):
        imports = by_id[target_id]["imports"]
        ext = [row for row in imports if len(row) == 3]
        assert len(ext) >= min_count
        keys = [(row[0], row[1]) for row in imports]
        assert keys == sorted(keys)
        for addr, name, providers in ext:
            assert isinstance(addr, int)
            assert isinstance(name, str)
            assert isinstance(providers, list) and providers
            assert providers == sorted(set(providers))
            for prov in providers:
                assert prov != target_id
                assert addr in func_addrs_by_img[prov]

    # Backward compatibility: every image's imports rows expose (int addr, str name)
    # at indices 0 and 1, and optional sorted providers list at index 2.
    for img in manifest["images"]:
        for row in img["imports"]:
            assert len(row) in (2, 3)
            assert isinstance(row[0], int)
            assert isinstance(row[1], str)
            if len(row) == 3:
                assert isinstance(row[2], list) and row[2]

    # Top-level code_trampolines and addr_data_symbols are present and sorted.
    trampolines = manifest["code_trampolines"]
    assert len(trampolines) >= 100
    assert trampolines == sorted(trampolines, key=lambda r: (r[0], r[1]))
    addr_data = manifest["addr_data_symbols"]
    assert len(addr_data) >= 1000
    assert addr_data == sorted(addr_data, key=lambda r: (r[0], r[1]))


def test_format_manifest_is_multiline_deterministic_and_roundtrips() -> None:
    sample = {
        "schema": 1,
        "sdk_names": ["DrawPrim", "SetSprt"],
        "aliases": {"0x80146888": {"symbol": "g_Actors", "addr": 0x80146888}},
        "code_trampolines": {"0x801D2F9C": ["emi/etc/start/08"]},
        "grown_struct_layouts": {"g_Actors": {"type": "Actor[34]", "size": 34 * 0x98}},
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


def test_manifest_schema_v1_sections() -> None:
    data = json.loads((ROOT / DEFAULT_OUTPUT).read_text())
    assert data["schema"] == "bof3.port-manifest/v1"
    assert "schema_version" not in data
    assert "grown_globals" not in data

    # data_only_overlays matches every image with zero functions.
    expected_data_only = sorted(img["id"] for img in data["images"] if not img["funcs"])
    got_data_only = [row["id"] for row in data["data_only_overlays"]]
    assert got_data_only == expected_data_only
    assert len(got_data_only) >= 20

    # overlay_slots covers every non-resident image exactly once.
    slot_ids = [row["id"] for rows in data["overlay_slots"].values() for row in rows]
    expected_non_resident = sorted(
        img["id"]
        for img in data["images"]
        if img["id"] not in ("exe/slus_004_22", "emi/etc/game/00")
    )
    assert sorted(slot_ids) == expected_non_resident

    # grown_struct_layouts exposes kind/dims/elem_size/owner/fields for all grown globals.
    layouts = data["grown_struct_layouts"]
    assert len(layouts) >= 48
    assert layouts["g_GfxOTHeads"]["type"] == "OT_TYPE*[8]"
    assert layouts["g_Battle"]["kind"] == "struct"
    assert layouts["g_Battle"]["elem_size"] == 0xFC
    assert len(layouts["g_Battle"]["fields"]) >= 50
    assert layouts["g_Actors"]["kind"] == "struct_array"
    assert layouts["g_Actors"]["dims"] == [34]
    assert layouts["g_Actors"]["elem_size"] == 0x98
    assert layouts["g_AreaDrawActors"]["kind"] == "ptr_array"
    assert layouts["g_AreaDrawActors"]["dims"] == [30]
    assert layouts["g_SysCurrentThread"]["kind"] == "ptr"
    assert layouts["D_801CD8D0"]["type"] == "ActorBase"
    assert layouts["g_Game"]["size"] == 0x450
    game_fields = dict(layouts["g_Game"]["fields"])
    assert game_fields[0x3DC] == "indicator.header.flags"
    assert "pad_3DC[0]" not in game_fields.values()


def test_c_field_paths_catches_removed_struct_member() -> None:
    from build.port_manifest import _check_c_field_paths

    bad_layout = {
        "g_Game": {
            "type": "GameState",
            "fields": [[0x3DC, "pad_3DC[0]"]],
        }
    }
    errors = _check_c_field_paths(ROOT, bad_layout, {})
    assert errors and any("pad_3DC" in line for line in errors)
