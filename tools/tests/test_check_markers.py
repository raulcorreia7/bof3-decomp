from __future__ import annotations

import check_markers
from check_markers import check_hand_units, check_text


def problems(text: str) -> list[str]:
    return [v.problem for v in check_text(text)]


def test_an_unmarked_definition_fails() -> None:
    assert problems("void f(void) {\n}\n") == [
        "no marker; a definition needs exactly one"
    ]


def test_the_marker_must_come_first_and_only_once() -> None:
    assert problems("static MATCH void f(void) {\n}\n") == [
        "the marker must be the first token of the definition"
    ]
    assert problems("MATCH MATCH void f(void) {\n}\n") == [
        "2 markers; a definition needs exactly one"
    ]


def test_braces_in_comments_strings_and_macros_do_not_count() -> None:
    text = (
        "#define BODY { if (x) { y(); } }\n"
        "/* void ghost(void) { */\n"
        "MATCH void f(void) {\n    g(\"}\", '{');\n}\n"
    )
    assert problems(text) == []


def test_a_draft_needs_its_ifdef_and_a_match_may_not_sit_in_it() -> None:
    draft = "#ifdef NON_MATCHING\nNON_MATCHING void f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
    assert problems(draft) == []
    assert problems("NON_MATCHING void f(void) {\n}\n") == [
        "NON_MATCHING outside `#ifdef NON_MATCHING`"
    ]
    assert problems(draft.replace("NON_MATCHING void", "MATCH void")) == [
        "MATCH inside a draft switch"
    ]


DRAFT = (
    "#if HAND_ASM_MODEL\nHAND_ASM void f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
)


def test_every_hand_file_needs_hand_asm_and_nothing_else_may_have_it() -> None:
    hand = ["asm/exe/x/hand/f.s"]
    assert check_hand_units(hand, {"a.c": DRAFT}) == []
    assert [
        v.problem for v in check_hand_units(hand, {"a.c": "INCLUDE_ASM(f);\n"})
    ] == ["hand-written assembly without HAND_ASM"]
    assert problems(DRAFT.replace("#if HAND_ASM_MODEL", "#ifdef NON_MATCHING")) == [
        "HAND_ASM outside `#if HAND_ASM_MODEL`"
    ]
    other = DRAFT.replace("f(", "g(")
    assert [v.problem for v in check_hand_units(hand, {"a.c": DRAFT + other})] == [
        "HAND_ASM on a function with no asm/*/hand/ file"
    ]


def test_a_hand_file_answers_to_the_symbol_it_exports(tmp_path) -> None:
    hand = tmp_path / "asm/exe/x/hand/func_80001000.s"
    hand.parent.mkdir(parents=True)
    hand.write_text(".globl f\nf:\n")
    assert check_hand_units([str(hand)], {"a.c": DRAFT}) == []
    assert [
        v.problem for v in check_hand_units([str(hand)], {"a.c": "INCLUDE_ASM(f);\n"})
    ] == ["hand-written assembly without HAND_ASM"]


def test_attempt_notes_are_rejected() -> None:
    assert problems("/* blocker */\nINCLUDE_ASM(f);\n") == [
        "comment above INCLUDE_ASM; drop it"
    ]
    assert problems("/* First difference: register. */\nMATCH void f(void) {}\n") == [
        "attempt note in a comment; a function is matched"
    ]
    assert problems("/* nonmatching unmeasured: draft. */\n") == [
        "attempt note in a comment; a function is matched"
    ]
    assert problems('MATCH void f(void) { char *s = "First difference:"; }\n') == []


def _land(monkeypatch, tmp_path, capsys, other: str = "") -> int:
    src = tmp_path / "src/a.c"
    src.parent.mkdir(parents=True)
    src.write_text(
        DRAFT.replace("#if HAND_ASM_MODEL", "#ifdef NON_MATCHING").replace(
            "HAND_ASM", "NON_MATCHING"
        )
    )
    sources = ["src/a.c"]
    if other:
        (tmp_path / "src/b.c").write_text(other)
        sources.append("src/b.c")
    added = (
        [("src/a.c", 1, "#ifdef NON_MATCHING")] if not other.startswith("MATCH") else []
    )
    monkeypatch.chdir(tmp_path)
    monkeypatch.setattr(check_markers, "added_lines", lambda ref: added)
    monkeypatch.setattr(check_markers, "tracked_sources", lambda: sources)
    monkeypatch.setattr(check_markers, "tracked_hand_files", lambda: [])
    return check_markers.main(["--diff", "REF"])


def test_the_diff_gate_fails_a_new_draft(monkeypatch, tmp_path, capsys) -> None:
    assert _land(monkeypatch, tmp_path, capsys) == 1
    assert "a draft cannot land" in capsys.readouterr().err


def test_the_diff_gate_fails_an_unmarked_definition_in_any_file(
    monkeypatch, tmp_path, capsys
) -> None:
    assert _land(monkeypatch, tmp_path, capsys, "void g(void) {\n}\n") == 1
    assert "src/b.c:1: g: no marker" in capsys.readouterr().err


def test_the_diff_gate_passes_a_marked_definition_without_a_draft(
    monkeypatch, tmp_path, capsys
) -> None:
    assert _land(monkeypatch, tmp_path, capsys, "MATCH void g(void) {\n}\n") == 0
