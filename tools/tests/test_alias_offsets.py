"""Tests for tools/checks/alias_offsets.py."""

from __future__ import annotations

import shutil

import pytest

from bof3.core.paths import ROOT
from checks import alias_offsets


@pytest.mark.skipif(shutil.which("clang") is None, reason="clang not installed")
def test_committed_match_h_aliases_match_retail_offsets() -> None:
    addr_of = alias_offsets._symbol_addresses(ROOT)
    text = (ROOT / "include" / "match" / "match.h").read_text(encoding="utf-8")
    aliases = alias_offsets.parse_aliases(text, addr_of)
    assert len(aliases) >= 300
    assert alias_offsets.check_aliases(ROOT, aliases) == []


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
