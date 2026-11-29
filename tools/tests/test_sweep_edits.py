"""sweep_edits leaves the source byte-for-byte as it was, even on a failed compile or an interrupt."""

from __future__ import annotations

from pathlib import Path

import pytest

import sweep_edits

DRAFT = (
    "#ifdef NON_MATCHING\n"
    "NON_MATCHING s32 func_80100000(s32 count) {\n"
    "    s32 i;\n"
    "    s32 total;\n"
    "\n"
    "    total = 0;\n"
    "    for (i = 0; i < count; i += 1) {\n"
    "        total = total + i;\n"
    "    }\n"
    "    return total;\n"
    "}\n"
    "#else\n"
    "INCLUDE_ASM(func_80100000);\n"
    "#endif\n"
)


def test_the_source_is_untouched_after_a_failed_compile_and_an_interrupt(
    tmp_path: Path,
) -> None:
    source = tmp_path / "src" / "func_80100000.c"
    source.parent.mkdir()
    source.write_bytes(DRAFT.encode())
    scratch = tmp_path / "scratch"
    scratch.mkdir()
    calls = []

    def judge(ref: str, path: Path) -> int | None:
        assert path.parent.parent == scratch
        calls.append(path.read_text())
        if len(calls) == 1:
            return 5
        if len(calls) == 2:
            return None
        raise KeyboardInterrupt

    with pytest.raises(KeyboardInterrupt):
        sweep_edits.sweep(
            "t@0x80100000", "func_80100000", source, False, judge, scratch
        )

    assert len(calls) == 3 and calls[1] != DRAFT
    assert source.read_bytes() == DRAFT.encode()
    assert not list(scratch.iterdir())


def _variants(text: str, cls: str) -> list[str]:
    return [
        sweep_edits.apply(text, edit)
        for c, _, edit in sweep_edits.variants(text)
        if c == cls
    ]


def test_join_call_moves_a_call_after_the_if_else_through_a_local() -> None:
    text = (
        "MATCH void f(s32 c) {\n"
        "    if (c) {\n"
        "        Queue(-Add(1), c);\n"
        "    } else {\n"
        "        Queue(-Add(2), c);\n"
        "    }\n"
        "}\n"
    )
    out = _variants(text, "u-join-call")
    assert any(
        "s16 v0;" in v and "v0 = Add(1);" in v and "v0 = Add(2);" in v
        and v.rstrip().endswith("Queue(-v0, c);\n}")
        for v in out
    )


def test_join_call_spells_the_local_out_in_each_arm() -> None:
    text = (
        "MATCH void f(s32 c) {\n"
        "    s32 n;\n"
        "    if (c) {\n"
        "        n = Add(1);\n"
        "    } else {\n"
        "        n = Add(2);\n"
        "    }\n"
        "    Queue(-n, c);\n"
        "}\n"
    )
    out = _variants(text, "u-join-call")
    assert any("Queue(-Add(1), c);" in v and "Queue(-Add(2), c);" in v for v in out)


def test_own_local_holds_a_value_read_twice() -> None:
    text = (
        "MATCH void f(Poly* p, s16 y) {\n"
        "    p->y0 = y + 2;\n"
        "    p->y1 = y + 2;\n"
        "}\n"
    )
    out = _variants(text, "v-own-local")
    assert (
        "MATCH void f(Poly* p, s16 y) {\n    s16 v0;\n"
        "    v0 = y + 2;\n    p->y0 = v0;\n    p->y1 = v0;\n}\n"
    ) in out


def test_own_local_stops_at_a_store_to_what_the_value_reads() -> None:
    text = (
        "MATCH void f(Poly* p, s16 y) {\n"
        "    p->y0 = y + 2;\n"
        "    y = 0;\n"
        "    p->y1 = y + 2;\n"
        "}\n"
    )
    out = _variants(text, "v-own-local")
    assert out and not any("p->y1 = v0" in v for v in out)


def test_chain_joins_two_stores_of_one_value_and_splits_a_chain() -> None:
    text = "MATCH void f(void) {\n    a.x = 2;\n    b.x = 2;\n    c = d = 0;\n}\n"
    out = _variants(text, "w-chain")
    assert "MATCH void f(void) {\n    a.x = b.x = 2;\n    c = d = 0;\n}\n" in out
    assert "MATCH void f(void) {\n    a.x = 2;\n    b.x = 2;\n    d = 0;\n    c = 0;\n}\n" in out


def test_operand_swap_keeps_a_cast_with_its_operand() -> None:
    text = "MATCH s32 f(s32 a, s32 b) {\n    return (s16)(a + 1) + (s16)(b << 1);\n}\n"
    out = _variants(text, "f-operand")
    assert "MATCH s32 f(s32 a, s32 b) {\n    return (s16)(b << 1) + (s16)(a + 1);\n}\n" in out
    assert not any("(s16)(b << 1) + (a + 1)" in v for v in out)


def test_cell_pointer_is_spelled_as_the_cell() -> None:
    text = (
        "MATCH void f(void) {\n"
        "    u8* total;\n"
        "    total = &g_Panel[2].count;\n"
        "    *total = 0;\n"
        "    g_List[*total] = 1;\n"
        "}\n"
    )
    out = _variants(text, "x-cell-pointer")
    assert out == [
        "MATCH void f(void) {\n    \n    \n    g_Panel[2].count = 0;\n"
        "    g_List[g_Panel[2].count] = 1;\n}\n"
    ]


def test_own_local_from_a_later_use_and_for_one_whole_value() -> None:
    text = (
        "MATCH void f(Poly* p, s16 y) {\n"
        "    p->y2 = y + 2;\n"
        "    p->y3 = y + 2;\n"
        "}\n"
    )
    out = _variants(text, "v-own-local")
    assert (
        "MATCH void f(Poly* p, s16 y) {\n    s16 v0;\n"
        "    p->y2 = y + 2;\n    v0 = y + 2;\n    p->y3 = v0;\n}\n"
    ) in out
    one = "MATCH void f(Poly* p, s16 y) {\n    p->y3 = y + 2;\n}\n"
    assert (
        "MATCH void f(Poly* p, s16 y) {\n    s16 v0;\n    v0 = y + 2;\n    p->y3 = v0;\n}\n"
    ) in _variants(one, "v-own-local")


def test_member_path_of_an_offset_from_the_unit_types() -> None:
    stabs = sweep_edits._Stabs(
        [
            "unsigned char:t11=r11;0;255;",
            "short:t8=r8;-32768;32767;",
            "Pos:T20=s4vx:8,0,16;vy:8,16,16;;",
            "Panel:T21=s8active:11,0,8;state:11,8,8;pos:20,16,32;;",
        ]
    )
    panel = stabs.names["Panel"]
    assert stabs.size(panel) == 8
    assert stabs.leaf(panel, 8, 8, False) == ".state"
    assert stabs.leaf(panel, 32, 16, True) == ".pos.vy"
    assert stabs.leaf(panel, 32, 8, False) is None
