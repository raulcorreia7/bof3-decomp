"""Ordering checks and the moves they mark fixable."""

from __future__ import annotations

from checks.order import (
    check_asserts,
    check_prototypes,
    check_symbols,
)


def check(text: str, fn) -> list:
    return fn("a.h", text.splitlines(keepends=True))


def test_assert_offsets_precede_size() -> None:
    bad = (
        "typedef struct S { u8 a; u8 b; } S;\n"
        "ASSERT_SIZE(S, 0x02);\n"
        "ASSERT_OFFSET(S, b, 0x01);\n"
        "ASSERT_OFFSET(S, a, 0x00);\n"
    )
    good = (
        "typedef struct S { u8 a; u8 b; } S;\n"
        "ASSERT_OFFSET(S, a, 0x00);\n"
        "ASSERT_OFFSET(S, b, 0x01);\n"
        "ASSERT_SIZE(S, 0x02);\n"
    )
    hits = check(bad, check_asserts)
    assert len(hits) == 1 and hits[0].fixable
    assert check(good, check_asserts) == []
    assert check(bad.replace("ASSERT_", "ASSERT_GUEST_"), check_asserts)


def test_prototypes_sort_with_their_address_comments() -> None:
    bad = (
        "/* func_801F2C04 */\nvoid Area_A(void);\n"
        "void func_801F2C30(void);\n"
        "/* func_801F2C14 */\nvoid Area_B(void);\n"
    )
    good = (
        "/* func_801F2C04 */\nvoid Area_A(void);\n"
        "/* func_801F2C14 */\nvoid Area_B(void);\n"
        "void func_801F2C30(void);\n"
    )
    hits = check(bad, check_prototypes)
    assert len(hits) == 1 and hits[0].fixable
    assert check(good, check_prototypes) == []


def test_symbols_rows_sort_per_table_with_comments() -> None:
    bad = (
        '["emi/a"]\n'
        'B = { addr = 0x801F2C30, type = "func" }\n'
        "# A's source.\n"
        'A = { addr = 0x801F2C04, type = "func" }\n'
        '["emi/b"]\n'
        "Z = { addr = 0x801D0C04 }\n"
        "Y = { addr = 0x801D0C00 }\n"
    )
    good = (
        '["emi/a"]\n'
        "# A's source.\n"
        'A = { addr = 0x801F2C04, type = "func" }\n'
        'B = { addr = 0x801F2C30, type = "func" }\n'
        '["emi/b"]\n'
        "Y = { addr = 0x801D0C00 }\n"
        "Z = { addr = 0x801D0C04 }\n"
    )
    hits = check(bad, check_symbols)
    assert len(hits) == 2 and all(h.fixable for h in hits)
    assert check(good, check_symbols) == []
