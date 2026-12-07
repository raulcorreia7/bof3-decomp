from __future__ import annotations

from check_c32 import classify, judge, kept_rows

FAIL = {
    "src/a.c": ("static-after-extern", "static declaration of 'f' follows non-static")
}


def test_a_failing_unit_needs_a_row_with_a_reason() -> None:
    hits, notes = judge(FAIL, "", {"src/a.c"})
    assert len(hits) == 1 and not notes
    hits, notes = judge(
        FAIL, "src/a.c\tstatic-after-extern\ta header calls it first\n", {"src/a.c"}
    )
    assert not hits and "a header calls it first" in notes[0]


def test_a_row_without_a_reason_fails() -> None:
    hits, _ = judge(FAIL, "src/a.c\tstatic-after-extern\t\n", {"src/a.c"})
    assert any("no reason" in h for h in hits)


def test_a_row_for_a_unit_that_compiles_is_stale() -> None:
    hits, _ = judge({}, "src/a.c\tother\twhy\n", {"src/a.c"})
    assert "stale row" in hits[0] and "compiles now" in hits[0]


def test_errors_fall_into_the_survey_classes() -> None:
    assert (
        classify("static declaration of ‘f’ follows non-static declaration")
        == "static-after-extern"
    )
    assert classify("lvalue required as left operand of assignment") == "cast-as-lvalue"
    assert classify("conflicting types for ‘f’") == "conflicting-declaration"
    assert classify("something else") == "other"
    assert kept_rows("# c\n\nu\tc\tr\n")[0] == {"u": ("c", "r")}
