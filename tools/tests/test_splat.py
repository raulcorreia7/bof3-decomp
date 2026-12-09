"""Tests for Splat layout rewriting, input digests, and split draft row classification."""

from __future__ import annotations

from pathlib import Path

from fixture import put_symbols

from bof3.resolve.layout import outside_sources
from build import split
from harness.splat import _from_common_folder, splat_input_digest

SPLAT = "sha1: 00\nsymbol_owners:\n  - exe/other\nsegments: []\n"


def test_rows_of_an_image_with_outside_files_name_them_from_the_common_folder(
    tmp_path: Path,
) -> None:
    (tmp_path / "src/engine/slus").mkdir(parents=True)
    (tmp_path / "src/engine/slus/data_80149800.c").write_text("")
    rows = (
        "      - [0x0, c, ../sound/SND_Init]\n"
        "      - [0x4, c, func_80000004]\n"
        "      - [0x8, .rodata, func_80000004]\n"
        "      - [0xC, .rodata, data_80149800]\n"
        "      - [0x10, .data, D_80000010]\n"
        "      - [0x14, lib, toolchains/psyq/3.7/libspu/s_gks]\n"
    )
    document = {
        "options": {"src_path": "src/engine/slus"},
        "segments": [{"subsegments": [["0x0", "c", "../sound/SND_Init"]]}],
    }
    options = {"src_path": "src/engine/slus"}
    out = _from_common_folder(tmp_path, document, rows, options)
    assert options["src_path"] == "src/engine"
    assert out.splitlines() == [
        "      - [0x0, c, sound/SND_Init]",
        "      - [0x4, c, slus/func_80000004]",
        "      - [0x8, .rodata, slus/func_80000004]",
        "      - [0xC, .rodata, slus/data_80149800]",
        "      - [0x10, .data, D_80000010]",
        "      - [0x14, lib, toolchains/psyq/3.7/libspu/s_gks]",
    ]


def test_rows_named_by_their_path_from_src_resolve_like_relative_rows(
    tmp_path: Path,
) -> None:
    (tmp_path / "src/engine/slus").mkdir(parents=True)
    rows = (
        "      - [0x0, c, engine/sound/SND_Init]\n"
        "      - [0x4, .rodata, engine/sound/SND_Init]\n"
        "      - [0x8, c, func_80000008]\n"
    )
    document = {
        "options": {"src_path": "src/engine/slus"},
        "segments": [{"subsegments": [["0x0", "c", "engine/sound/SND_Init"]]}],
    }
    options = {"src_path": "src/engine/slus"}
    out = _from_common_folder(tmp_path, document, rows, options)
    assert options["src_path"] == "src/engine"
    assert out.splitlines() == [
        "      - [0x0, c, sound/SND_Init]",
        "      - [0x4, .rodata, sound/SND_Init]",
        "      - [0x8, c, slus/func_80000008]",
    ]
    assert outside_sources(document | {"options": {"src_path": "src/engine/slus"}}) == (
        "src/engine/sound/SND_Init.c",
    )


def _stamp_repo(tmp_path: Path, a: str, b: str) -> Path:
    for target in ("a", "b", "other"):
        (tmp_path / "config/exe" / target).mkdir(parents=True, exist_ok=True)
        (tmp_path / "config/exe" / target / "splat.yaml").write_text(SPLAT)
    put_symbols(tmp_path, f'["exe/a"]\n{a}\n["exe/b"]\n{b}\n["exe/other"]\n')
    return tmp_path


def test_splat_digest_tracks_own_rows_and_layout_segments(tmp_path: Path) -> None:
    row = 'F = {{ addr = 0x10, type = "func", source = "{}" }}\n'
    root = _stamp_repo(tmp_path, row.format("x"), row.format("x"))
    before_a = splat_input_digest(root, "exe/a")
    before_b = splat_input_digest(root, "exe/b")
    _stamp_repo(tmp_path, row.format("x").replace("F =", "G ="), row.format("x"))
    assert splat_input_digest(root, "exe/a") != before_a
    assert splat_input_digest(root, "exe/b") == before_b

    before_seg = splat_input_digest(root, "exe/a")
    (root / "config/exe/a/splat.yaml").write_text(
        SPLAT.replace("segments: []", "segments: [[0, bin, x]]")
    )
    assert splat_input_digest(root, "exe/a") != before_seg


def test_draft_rows_name_only_sources_with_a_draft_function(tmp_path: Path) -> None:
    (tmp_path / "src/a").mkdir(parents=True)
    (tmp_path / "src/a/draft.c").write_text(
        "NON_MATCHING void f(void) {}\n", encoding="utf-8"
    )
    (tmp_path / "src/a/plain.c").write_text(
        "void g(void) {}\n// NON_MATCHING in a comment\n", encoding="utf-8"
    )
    rows = [
        "c\tn1\tsrc/a/draft.c\tasm/a",
        "c\tn2\tsrc/a/plain.c\tasm/a",
        "s\tn3\tasm/x.s",
        "b\tn4\tbin/x.bin",
    ]
    result = split.draft_rows(tmp_path, rows)
    assert len(result) == 1
    d, name, source, asm_dir = result[0].split("\t")
    assert (d, source, asm_dir) == ("d", "src/a/draft.c", "asm/a")
    assert name != "n1" and name.endswith(".o")
