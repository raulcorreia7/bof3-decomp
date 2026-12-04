"""try_variants swaps a variant into the definition the build compiles."""

from __future__ import annotations

import try_variants

DRAFT = (
    "#ifdef NON_MATCHING\n"
    "NON_MATCHING void func_80100000(void) {\n"
    "    old();\n"
    "}\n"
    "#else\n"
    "INCLUDE_ASM(func_80100000);\n"
    "#endif\n"
)


def _apply(source: str, name: str, text: str) -> str:
    start, end = try_variants.function_span(source, name)
    return source[:start] + text + source[end:]


def test_a_variant_replaces_the_draft_not_the_include_asm_line() -> None:
    result = _apply(
        DRAFT, "func_80100000", "NON_MATCHING void func_80100000(void) {}\n"
    )
    assert "old();" not in result
    assert "INCLUDE_ASM(func_80100000);" in result


def test_parallel_trials_leave_source_alone_and_choose_first_exact(
    tmp_path, monkeypatch, capsys
) -> None:
    source = tmp_path / "source.c"
    source.write_text(DRAFT)
    variants = tmp_path / "variants.py"
    variants.write_text(
        'NAME = "func_80100000"\n'
        'V = {tag: f"NON_MATCHING void {NAME}(void) {{ {tag}(); }}" '
        'for tag in ("miss", "first", "second")}\n'
    )
    output = tmp_path / "winner.c"

    def run(_root, *_args, source, merged, cand_out):
        trial = source.read_text()
        assert (tmp_path / "source.c").read_text() == DRAFT
        if "miss();" in trial:
            return try_variants.MatchResult(1, "! different\n")
        return try_variants.MatchResult(
            0, "match: psx@0x80100000 func_80100000, 4 bytes\n"
        )

    monkeypatch.setattr(try_variants, "run_match", run)
    assert (
        try_variants.main(
            [
                "psx@0x80100000",
                str(source),
                str(variants),
                "-j",
                "3",
                "--output",
                str(output),
            ]
        )
        == 0
    )
    assert "first();" in output.read_text()
    assert source.read_text() == DRAFT
    assert "first => MATCH" in capsys.readouterr().out


def test_failed_trials_write_neither_source_nor_output(tmp_path, monkeypatch) -> None:
    source = tmp_path / "source.c"
    source.write_text(DRAFT)
    variants = tmp_path / "variants.py"
    variants.write_text('NAME = "func_80100000"\nV = {"bad": "invalid candidate"}\n')
    output = tmp_path / "winner.c"
    monkeypatch.setattr(
        try_variants,
        "run_match",
        lambda *_args, **_kw: try_variants.MatchResult(2, "compile failed"),
    )
    assert (
        try_variants.main(
            ["psx@0x80100000", str(source), str(variants), "--output", str(output)]
        )
        == 1
    )
    assert source.read_text() == DRAFT
    assert not output.exists()


def test_combinations_keep_each_hypothesis_whole_and_skip_conflicts():
    base = "start\nold type\nread\nuse\nend"
    retype = "start\nnew type\nread\nnew use\nend"
    alter = "start\nold type\nother read\nuse\nend"
    conflict = "start\nold type\nread\nother use\nend"
    trials = dict(
        try_variants.combined_trials(
            base, {"retype": retype, "alter": alter, "conflict": conflict}
        )
    )
    assert trials["retype+alter"] == "start\nnew type\nother read\nnew use\nend"
    assert trials["alter+conflict"] == "start\nold type\nother read\nother use\nend"
    assert not any("retype" in tag and "conflict" in tag for tag in trials)


def test_competing_insertions_do_not_acquire_an_arbitrary_order():
    trials = dict(
        try_variants.combined_trials("a\nb", {"x": "a\nx\nb", "y": "a\ny\nb"})
    )
    assert list(trials) == ["x", "y"]
