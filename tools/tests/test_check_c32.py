from __future__ import annotations

from check_c32 import classify, judge

FAIL = {
    "src/a.c": ("static-after-extern", "static declaration of 'f' follows non-static")
}


def test_every_failing_unit_is_a_hit() -> None:
    assert judge({}) == []
    hits = judge(FAIL)
    assert len(hits) == 1
    assert "src/a.c" in hits[0] and "static-after-extern" in hits[0]


def test_errors_fall_into_the_survey_classes() -> None:
    assert (
        classify("static declaration of ‘f’ follows non-static declaration")
        == "static-after-extern"
    )
    assert classify("lvalue required as left operand of assignment") == "cast-as-lvalue"
    assert classify("conflicting types for ‘f’") == "conflicting-declaration"
    assert classify("something else") == "other"
