"""Tests for tools/checks/alias_offsets.py."""

from __future__ import annotations

import shutil

import pytest

from bof3.core.paths import ROOT
from checks import alias_offsets


@pytest.mark.skipif(shutil.which("clang") is None, reason="clang not installed")
def test_scaled_pointer_alias_is_caught() -> None:
    addr_of = alias_offsets._symbol_addresses(ROOT)
    bad = [
        alias_offsets.AliasSpec(
            "TEST_BAD_BANK",
            0x8014871C,
            "g_SndBankSE",
            addr_of["g_SndBankSE"],
            "(g_SndBankSE + 0x7C)",
        )
    ]
    errors = alias_offsets.check_aliases(
        ROOT, bad, extra_defines=["#define TEST_BAD_BANK (g_SndBankSE + 0x7C)"]
    )
    assert len(errors) == 1
    assert "0x3C10" in errors[0]
    assert "0x7C" in errors[0]


def test_pad_field_alias_macro_is_caught(tmp_path) -> None:
    inc = tmp_path / "include" / "match"
    inc.mkdir(parents=True)
    hdr = inc / "match.h"
    hdr.write_text(
        "#define D_801490CF (&g_UIMessageState.pad_2F)\n"
        "#define D_801490D0 (g_UIMessageState.choice_row_y)\n",
        encoding="utf-8",
    )
    errors = alias_offsets.check_no_pad_alias_macros(tmp_path)
    assert len(errors) == 1
    assert "D_801490CF" in errors[0]
    assert ".pad_2F" in errors[0]


def test_resident_mem_addr_is_caught(tmp_path) -> None:
    inc = tmp_path / "include" / "scenario"
    inc.mkdir(parents=True)
    src = tmp_path / "src"
    src.mkdir(parents=True)
    (inc / "bad.h").write_text(
        "#define RES_BASE 0x80140000u\n"
        "#define BAD_PTR MEM_PTR(u8, RES_BASE)\n"
        "#if defined(TARGET_PSX) && TARGET_PSX\n"
        "#define PSX_ONLY_PTR MEM_PTR(u8, 0x80145E98u)\n"
        "#else\n"
        "#define OK_ARENA MEM_PTR(u8, 0x80010000u)\n"
        "#endif\n",
        encoding="utf-8",
    )
    errors = alias_offsets.check_no_resident_mem_addr(tmp_path)
    assert len(errors) == 1
    assert "0x80140000" in errors[0]


def test_arena_extern_is_caught(tmp_path) -> None:
    inc = tmp_path / "include"
    inc.mkdir(parents=True)
    (tmp_path / "src").mkdir()
    (inc / "bad.h").write_text(
        "extern u16 D_800C1A70;\n"  # a save-image field no image defines
        "/* D_80104001 */\n"
        "extern u8 g_MapByte;\n"  # a map-bundle byte named through its breadcrumb
        "extern u8 D_800C1A40[];\n"  # defined below by an overlay loaded over the save image
        "#if defined(TARGET_PSX) && TARGET_PSX\n"
        "extern u8 D_80104002;\n"
        "#endif\n",
        encoding="utf-8",
    )
    (tmp_path / "src" / "boss.c").write_text(
        "u8 D_800C1A40[12] = {0};\n", encoding="utf-8"
    )
    errors = alias_offsets.check_no_arena_externs(tmp_path)
    assert [e.split(":")[1] for e in errors] == ["1", "3"]


def test_parse_aliases_supports_bss_aliases_header() -> None:
    text = (
        "#if TARGET_PSX\n"
        "#define PARTY_MENU_FLAGS() (PARTY_STATE_PTR->menu_flags)\n"
        "#else\n"
        "#define g_GameAreaId (g_GameArea.area_id)\n"
        "#define D_80148650 (g_MenuStep.step)\n"
        "#endif\n"
    )
    addr_of = {
        "g_GameArea": 0x80143F00,
        "g_GameAreaId": 0x80143F00,
        "g_MenuStep": 0x80148650,
    }
    parsed = alias_offsets.parse_aliases(text, addr_of)
    assert [(a.name, a.owner, a.addr) for a in parsed] == [
        ("g_GameAreaId", "g_GameArea", 0x80143F00),
        ("D_80148650", "g_MenuStep", 0x80148650),
    ]
