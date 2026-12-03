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

    def run(_root, *_args, source, merged):
        trial = source.read_text()
        assert (tmp_path / "source.c").read_text() == DRAFT
        if "miss();" in trial:
            return try_variants.MatchResult(1, "! different\n")
        return try_variants.MatchResult(0, "match: exact\n")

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
