"""`bof3.report` classifies the differences between retail and candidate rows."""

from __future__ import annotations

from bof3 import report


def rows(*text: str) -> list[report.Row]:
    return report.parse(
        "\n".join(f"8000{i:04X}:  00000000  {t}" for i, t in enumerate(text))
    )


def test_a_register_swap_is_a_register_difference_with_a_map() -> None:
    found = report.diff(
        rows("addu $v0,$a0,$a1", "jr $ra"), rows("addu $v1,$a0,$a1", "jr $ra")
    )
    assert found["classes"] == {"register": 1}
    assert found["regs"] == {("$v0", "$v1"): 1}


def test_neighbours_in_the_other_order_count_as_one_swap() -> None:
    found = report.diff(
        rows("lw $a0,0($s0)", "lw $a1,4($s0)"), rows("lw $a1,4($s0)", "lw $a0,0($s0)")
    )
    assert found["swaps"] == 1
    assert not found["classes"]


def test_opcode_immediate_and_branch_target_are_told_apart() -> None:
    assert (
        report.kind((" ", "addu", "$a0,$a1,$a2"), (" ", "subu", "$a0,$a1,$a2"))
        == "opcode"
    )
    assert (
        report.kind((" ", "addiu", "$a0,$a1,4"), (" ", "addiu", "$a0,$a1,8"))
        == "immediate"
    )
    assert (
        report.kind((" ", "beqz", "$a0,80001000"), (" ", "beqz", "$a0,80001008"))
        == "branch target"
    )


def test_a_shorter_candidate_is_missing_instructions() -> None:
    found = report.diff(rows("nop", "nop", "jr $ra"), rows("nop", "nop"))
    assert found["classes"] == {"missing": 1}
    assert found["first"][1] is None


def test_the_frame_comes_from_the_first_stack_adjustment() -> None:
    assert report.frame(rows("addiu $sp,$sp,-24", "jr $ra")) == "24"
    assert report.frame(rows("jr $ra")) == "none"


def test_helpers_are_counted_inside_the_named_function_only() -> None:
    source = (
        "void other(void) { FAKE_BARRIER(); }\n"
        'void f(int a) {\n  register int x asm("$s0");\n  FAKE_BARRIER();\n  FAKE_BARRIER();\n}\n'
    )
    assert report.helpers(source, "f") == ["FAKE_BARRIER x2", "register x1"]


def test_the_report_is_deterministic_and_names_the_first_divergence() -> None:
    args = (
        "differs",
        rows("addiu $sp,$sp,-16", "addu $v0,$a0,$a1"),
        rows("addiu $sp,$sp,-24", "addu $v1,$a0,$a1"),
        [],
        [],
    )
    text = report.render(*args)
    assert text == report.render(*args)
    assert "frame: retail 16, candidate 24" in text
    assert "first divergence: instruction 1 at 80000000" in text
    assert "1 immediate, 1 register" in text
    assert "$v0->$v1 x1" in text
