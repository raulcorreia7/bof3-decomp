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
        "s16 v0;" in v
        and "v0 = Add(1);" in v
        and "v0 = Add(2);" in v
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


def test_operand_swap_keeps_a_cast_with_its_operand() -> None:
    text = "MATCH s32 f(s32 a, s32 b) {\n    return (s16)(a + 1) + (s16)(b << 1);\n}\n"
    out = _variants(text, "f-operand")
    assert (
        "MATCH s32 f(s32 a, s32 b) {\n    return (s16)(b << 1) + (s16)(a + 1);\n}\n"
        in out
    )
    assert not any("(s16)(b << 1) + (a + 1)" in v for v in out)


def test_local_move_gives_a_value_its_own_local_and_swaps_a_neighbour() -> None:
    text = (
        "MATCH void f(POLY_G4* poly, s16 x, s16 y, s16 w) {\n"
        "    poly->y2 = y + 2;\n"
        "    poly->x1 = x + w;\n"
        "    poly->y3 = y + 2;\n"
        "    poly->y0 = y + 2;\n"
        "}\n"
    )
    out = _variants(text, "v-local-move")
    assert (
        "MATCH void f(POLY_G4* poly, s16 x, s16 y, s16 w) {\n"
        "    s16 v0;\n"
        "    poly->x1 = x + w;\n"
        "    poly->y2 = y + 2;\n"
        "    v0 = y + 2;\n"
        "    poly->y3 = v0;\n"
        "    poly->y0 = v0;\n"
        "}\n"
    ) in out


def test_local_move_leaves_a_value_whose_operand_is_stored_between() -> None:
    text = (
        "MATCH void f(s16* out, s16 y) {\n"
        "    out[0] = y + 2;\n"
        "    y = 0;\n"
        "    out[1] = y + 2;\n"
        "}\n"
    )
    assert not _variants(text, "v-local-move")


def test_read_increment_drops_the_copy_local() -> None:
    text = (
        "MATCH void f(u8* ids) {\n"
        "    u8  command;\n"
        "    u32 type;\n"
        "    u8  count;\n"
        "    s32 cmds;\n"
        "\n"
        "    cmds    = *ids++;\n"
        "    command = cmds;\n"
        "    type    = command & 0xC0;\n"
        "    count   = cmds & 0xF;\n"
        "    Use(command, type, count, ids);\n"
        "}\n"
    )
    out = _variants(text, "x-read-increment")
    assert any(
        "cmds" not in v
        and "    count   = *ids & 0xF;\n    command = *ids++;\n    type    = command & 0xC0;\n"
        in v
        for v in out
    )


def test_read_increment_keeps_a_copy_read_after_a_call() -> None:
    text = (
        "MATCH void f(u8* ids) {\n"
        "    s32 c;\n"
        "\n"
        "    c = *ids++;\n"
        "    Use(ids);\n"
        "    Use(c);\n"
        "}\n"
    )
    assert not _variants(text, "x-read-increment")


def test_record_pointer_retypes_or_drops_a_byte_pointer_into_a_table(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    stabs = sweep_edits._Stabs(
        [
            "u8:t2=r2;0;255;",
            "Rec:t1=s4active:2,0,8;panel:2,8,8;mode:2,16,8;state:2,24,8;;",
        ]
    )
    source = tmp_path / "unit.c"
    source.write_text("")
    monkeypatch.setattr(sweep_edits, "_unit_stabs", lambda ref, src: stabs)
    monkeypatch.setattr(
        sweep_edits,
        "_addresses",
        lambda target: {"g_Table": 0x80100000, "g_Alias": 0x80100008},
    )
    types = {"g_Table": ("Rec", True), "g_Alias": ("Rec", False)}
    monkeypatch.setattr(sweep_edits, "global_type", types.get)
    monkeypatch.setattr(
        sweep_edits, "_array_len", lambda name: 4 if name == "g_Table" else None
    )
    monkeypatch.setitem(sweep_edits._UNIT, "ref", "t@0x80100000")
    monkeypatch.setitem(sweep_edits._UNIT, "source", source)
    text = (
        "MATCH void f(void) {\n"
        "    volatile u8* flag;\n"
        "\n"
        "    flag     = &g_Alias.state;\n"
        "    *flag    = 1;\n"
        "    flag[-4] = 1;\n"
        "    g_Table[3].active = 0;\n"
        "}\n"
    )
    out = _variants(text, "w-record-pointer")
    assert (
        "MATCH void f(void) {\n"
        "\n"
        "    g_Table[2].state    = 1;\n"
        "    g_Table[1].state = 1;\n"
        "    g_Table[3].active = 0;\n"
        "}\n"
    ) in out
    assert any(
        "Rec* flag;" in v
        and "flag     = &g_Alias;" in v
        and "flag->state    = 1;" in v
        and "flag[-1].state = 1;" in v
        and "flag[1].active = 0;" in v
        for v in out
    )
