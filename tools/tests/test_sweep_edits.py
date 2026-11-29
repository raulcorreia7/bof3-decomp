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
