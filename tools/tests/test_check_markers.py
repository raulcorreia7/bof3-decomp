from __future__ import annotations

from checks import markers as check_markers
from checks.markers import check_hand_units, check_text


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


HAND = "#if USE_ASM\nINCLUDE_ASM(f);\n#else\nvoid f(void) {\n}\n#endif\n"


def test_every_hand_file_needs_a_use_asm_model_and_nothing_else_may_have_one() -> None:
    hand = ["asm/exe/x/hand/f.s"]
    assert problems(HAND) == []
    assert check_hand_units(hand, {"a.c": HAND}) == []
    assert [
        v.problem for v in check_hand_units(hand, {"a.c": "INCLUDE_ASM(f);\n"})
    ] == ["hand-written assembly without `#if USE_ASM` C model"]
    assert problems(
        "#if USE_ASM\nMATCH void f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
    ) == ["MATCH inside `#if USE_ASM`"]
    assert problems(HAND.replace("void f", "MATCH void f")) == [
        "MATCH inside `#if USE_ASM`"
    ]
    assert problems(
        "#if USE_ASM\nvoid f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
    ) == ["no marker; a definition needs exactly one"]
    other = HAND.replace("f(", "g(")
    assert [v.problem for v in check_hand_units(hand, {"a.c": HAND + other})] == [
        "C model in `#else` of `#if USE_ASM` with no asm/*/hand/ file"
    ]


def test_a_hand_file_answers_to_the_symbol_it_exports(tmp_path) -> None:
    hand = tmp_path / "asm/exe/x/hand/func_80001000.s"
    hand.parent.mkdir(parents=True)
    hand.write_text(".globl f\nf:\n")
    assert check_hand_units([str(hand)], {"a.c": HAND}) == []
    assert [
        v.problem for v in check_hand_units([str(hand)], {"a.c": "INCLUDE_ASM(f);\n"})
    ] == ["hand-written assembly without `#if USE_ASM` C model"]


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
        "#ifdef NON_MATCHING\nNON_MATCHING void f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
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


def test_typedef_with_macro_args_does_not_trigger_kr_params() -> None:
    text = (
        "typedef GUEST_CELL_OF(ActorModeCallback) ActorModeCell;\n"
        "typedef struct Foo {\n"
        "    int x;\n"
        "} Foo;\n"
        "MATCH void f(void) {}\n"
    )
    assert problems(text) == []
