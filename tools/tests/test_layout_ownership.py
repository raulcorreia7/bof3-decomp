"""Tests for tools/checks/layout_ownership.py."""

from __future__ import annotations

from bof3.link.symbols import Entry
from checks.layout_ownership import check_image


def test_layout_ownership_catches_unowned_gap_and_overlap() -> None:
    rows = [
        Entry(name="a", addr=0x8012C000, type="u32", size=0x10),
        # Unowned 0x20-byte gap at 0x8012C010..0x8012C030
        Entry(name="b", addr=0x8012C030, type="u32", size=0x10),
        # 4-byte overlap at 0x8012C03C..0x8012C040
        Entry(name="c", addr=0x8012C03C, type="u32", size=0x4),
        # Missing size
        Entry(name="d", addr=0x8017F900, type="u32", size=None),
    ]
    findings, _ = check_image("exe/slus_004_22", rows)
    kinds = sorted(f.kind for f in findings)
    assert kinds == ["gap", "nosize", "overlap"]
    gap = next(f for f in findings if f.kind == "gap")
    assert gap.size == 0x20
    assert gap.after == "a"
    assert gap.before == "b"
    overlap = next(f for f in findings if f.kind == "overlap")
    assert overlap.size == 4
    assert overlap.after == "b"
    assert overlap.before == "c"
