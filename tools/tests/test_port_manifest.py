from __future__ import annotations

import json
import struct
from pathlib import Path

from bof3.core.io import repo_layout
from build.port_manifest import _boss_overlay_imports

ROOT = Path(repo_layout().root)


def test_boss_overlay_imports_extracts_symbolic_and_gap_refs(tmp_path: Path) -> None:
    sym_unit = tmp_path / "src/battle_03.c"
    sym_unit.parent.mkdir(parents=True)
    sym_unit.write_text(
        "Callback t[] = { func_800C18FC, func_800C1804, func_800C18FC, func_800C9999 };\n"
    )
    gap_unit = tmp_path / "src/battle_15.c"
    words = [0x800ABC28, 0x800C1E50, 0x800C18FC] + [0x800ABC28] * 53
    raw_bytes = ", ".join(f"0x{b:02X}" for b in struct.pack("<56I", *words))
    gap_unit.write_text(f"static u8 s_gap_800B5108[224] = {{ {raw_bytes} }};\n")

    providers = {
        0x800C1804: ["emi/boss/boss002/16", "emi/boss/boss008/16"],
        0x800C18FC: ["emi/boss/boss004/13", "emi/boss/boss037/16"],
        0x800C1E50: ["emi/boss/boss001/13"],
    }

    got_sym = _boss_overlay_imports(
        tmp_path, {"units": [{"file": "src/battle_03.c"}]}, providers
    )
    assert got_sym == [
        [0x800C1804, "func_800C1804", ["emi/boss/boss002/16", "emi/boss/boss008/16"]],
        [0x800C18FC, "func_800C18FC", ["emi/boss/boss004/13", "emi/boss/boss037/16"]],
    ]

    got_gap = _boss_overlay_imports(
        tmp_path, {"units": [{"file": "src/battle_15.c"}]}, providers
    )
    assert got_gap == [
        [0x800C18FC, "func_800C18FC", ["emi/boss/boss004/13", "emi/boss/boss037/16"]],
        [0x800C1E50, "func_800C1E50", ["emi/boss/boss001/13"]],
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
