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
