"""Consolidated unit tests for build, disc, splat, symbol, and match tools."""

from __future__ import annotations

import hashlib
import json
import os
import shutil
import subprocess
import sys
import tomllib
from collections import Counter
from pathlib import Path
from struct import pack
from types import SimpleNamespace

import pytest

from bof3.adapters.config import put_symbols
from bof3.core import disc, disc_image
from bof3.core.paths import ASM, BUILD, CONFIG, ROOT
from bof3.emi import archive
from bof3.link import symbols
from bof3.link.symbols import LinkError, Scan
from bof3.resolve.ids import TargetId
from bof3.resolve.layout import outside_sources
from bof3.resolve.manifests import SectionPlacement, TargetManifest
from build import array_sizes, message_ids, split
from harness import direct
from harness import link_script as script
from harness.splat import (
    _clean_asm_tree,
    _extract_functions,
    _flatten_asm_tree,
    _from_common_folder,
    splat_input_digest,
)

# --- test_build_tools.py ---


def test_rewrite_names_the_site_once() -> None:
    names = {60: "MSG_060"}
    once = message_ids.rewrite_text("UI_MessageStartArea(60);", names)
    assert once == "UI_MessageStartArea(MSG_060);"
    assert message_ids.rewrite_text(once, names) == once
    assert (
        message_ids.rewrite_text("/* UI_MessageRequest(60) */", names)
        == "/* UI_MessageRequest(60) */"
    )


def test_branch_on_the_quotient_keeps_its_delay_nop() -> None:
    maspsx_dir = str(ROOT / "third_party/maspsx")
    if maspsx_dir not in sys.path:
        sys.path.insert(0, maspsx_dir)
    from maspsx import MaspsxProcessor

    lines = ["div\t$2,$5,$4", "bgtz\t$2,.L1", "multu\t$4,$8", "addu\t$6,$6,-1", ".L1:"]
    out = MaspsxProcessor(lines, expand_div=True).process_lines()
    out = [line.split("#")[0].strip() for line in out if not line.startswith("#")]
    at = out.index("bgtz\t$2,.L1")
    assert out[at + 1 : at + 3] == ["nop", "multu\t$4,$8"]


def test_emi_archive_replaces_one_payload_and_preserves_retail_layout(
    tmp_path: Path,
) -> None:
    header = pack("<II8s", 2, 1, b"MATH_TBL")
    first = pack("<II4sHH", 3, 0x80100000, b"abc", 0, 0x2E2E)
    second = pack("<II4sHH", 1, 0, b"x", 3, 0x2E2E)
    table = (header + first + second).ljust(0x800, b".")
    source = tmp_path / "input.EMI"
    source.write_bytes(table + b"abc".ljust(0x800, b"_") + b"x".ljust(0x800, b"_"))
    folder = tmp_path / "entries"
    archive.extract(source, folder)
    assert (folder / "0.bin").read_bytes() == b"abc"
    assert (folder / "1.bin").read_bytes() == b"x"
    output = tmp_path / "output.EMI"
    replacement = tmp_path / "replacement.bin"
    replacement.write_bytes(b"yz")
    archive.pack(folder, output, {1: replacement})
    second = pack("<II4sHH", 2, 0, b"yz", 3, 0x2E2E)
    table = (header + first + second).ljust(0x800, b".")
    assert output.read_bytes() == table + b"abc".ljust(0x800, b"_") + b"yz".ljust(
        0x800, b"_"
    )


def test_direct_cache_hits_and_invalidates_on_file_or_directory_change(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    monkeypatch.setattr(direct, "CACHE_DIR", str(tmp_path / "cache"))
    root = tmp_path / "repo"
    root.mkdir()
    source = root / "a.c"
    header = root / "a.h"
    source.write_text('#include "a.h"\n')
    header.write_text("#define N 1\n")
    cache = direct.DirectCache(root, "check")
    key = cache.key(["flags", "a.c"])
    watch = direct.make_watch(root, "a.c", ["a.c", "a.h"], ["-I."])
    cache.store(key, {"needed": ["a"], "defined": ["b"]}, watch)
    assert cache.load(key) == {"needed": ["a"], "defined": ["b"]}
    header.write_text("#define N 2\n")
    assert cache.load(key) is None
    cache.store(key, {"ok": True}, watch)
    (root / "new.h").write_text("\n")
    assert cache.load(key) is None


def test_direct_cache_namespaces_are_independent(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    monkeypatch.setattr(direct, "CACHE_DIR", str(tmp_path / "cache"))
    root = tmp_path / "repo"
    root.mkdir()
    first = direct.DirectCache(root, "one")
    second = direct.DirectCache(root, "two")
    assert first.key(["a"]) != second.key(["a"])
    first.store(first.key(["a"]), "value", [])
    assert first.load(first.key(["a"])) == "value"
    assert second.load(first.key(["a"])) is None


def test_array_size_declarations() -> None:
    source = """
    extern const u8 table[][0x10U];
    struct Record { short bytes[2]; };
    void (*handlers[3])(void);
    FAKE_ALIAS_DECL(s32 words[]);
    void draw(int rows[4]) {
        static char *names
            [5] = {0};
    }
    """
    assert array_sizes.violations(source) == [
        "table",
        "table",
        "bytes",
        "handlers",
        "words",
        "rows",
        "names",
    ]


def test_array_size_named_bounds_and_expressions() -> None:
    source = """
    #define READ() table[0]
    /* extern int fake[]; */
    char text[LEN] = "int fake[4];";
    int grid[ROWS][COLS + 1];
    if (grid[1][0]) return table[2];
    int row = table[3];
    """
    assert array_sizes.violations(source) == []


def test_array_size_main_rejects_any_violation(
    monkeypatch: pytest.MonkeyPatch,
) -> None:
    monkeypatch.setattr("sys.argv", ["array_sizes.py"])
    for count, expected in [(0, 0), (1, 1), (2, 1)]:
        monkeypatch.setattr(
            array_sizes,
            "scan",
            lambda n=count: Counter({"test.c:data": n}) if n else Counter(),
        )
        assert array_sizes.main() == expected


def test_array_size_qualified_array_types() -> None:
    source = """
    extern PORT(const) u8 slots[12];
    extern Callback const handlers[];
    Callback const handlers[] = {callback};
    """
    assert array_sizes.violations(source) == ["slots", "handlers", "handlers"]


def test_split_tree_is_flattened_and_keeps_data(tmp_path: Path) -> None:
    base = tmp_path / "build/asm" / "emi" / "test" / "00"
    data = base / "data"
    data.mkdir(parents=True)
    (data / "D_80000010.data.s").write_text(".word 1\n")
    nested = base / "764"
    nested.mkdir()
    (nested / "func_80000020.s").write_text(
        "nonmatching func_80000020, 0x8\n"
        "glabel func_80000020\n"
        "jr $ra\n"
        "nop\n"
        "endlabel func_80000020\n"
    )
    (base / "764.s").write_text(
        "nonmatching func_80000030, 0x8\n"
        "glabel func_80000030\n"
        "jr $ra\n"
        "nop\n"
        "endlabel func_80000030\n"
        "\n"
        "nonmatching func_80000038, 0x8\n"
        "glabel func_80000038\n"
        "jr $ra\n"
        "nop\n"
        "endlabel func_80000038\n"
    )

    _flatten_asm_tree(base)
    _extract_functions(base)

    assert not nested.exists()
    assert (base / "func_80000020.s").is_file()
    assert (base / "func_80000030.s").is_file()
    assert (base / "func_80000038.s").is_file()
    assert (base / "764.s").is_file()
    assert (data / "D_80000010.data.s").is_file()

    _clean_asm_tree(base)

    assert not (base / "func_80000020.s").exists()
    assert not (base / "data").exists()


def test_a_function_of_a_unit_keeps_the_unit_header(tmp_path: Path) -> None:
    header = (
        '.include "macro.inc"\n\n.set noat\n.set noreorder\n\n.section .text, "ax"\n\n'
    )
    body = "nonmatching func_80000040, 0x8\nglabel func_80000040\nnop\nnop\nendlabel func_80000040\n"
    (tmp_path / "unit.s").write_text(header + body + "\n" + body.replace("40", "48"))

    _extract_functions(tmp_path)

    assert (tmp_path / "func_80000048.s").read_text() == header + body.replace(
        "40", "48"
    )


_LINK_TARGET = "emi/etc/start/08"
_LINK_SPLAT = (
    "    .rodata 0x801E1000 : AT(0)\n"
    "    {\n"
    "        build/src/start/func_801E1C20.c.o(.rodata);\n"
    "    }\n"
)
_LINK_WRAPPER = "build/p2/emi/etc/start/08/placements/func_801E1C20.rodata.s.o(.rodata)"


def _prepare_link(
    root: Path, monkeypatch: pytest.MonkeyPatch, state: str
) -> script.Prepared:
    unit = SimpleNamespace(name="func_801E1C20", vaddr=0x801E1C20, source=None)
    manifest = SimpleNamespace(
        binary="build/bin/start.bin",
        splat=f"{CONFIG}/{_LINK_TARGET}/splat.yaml",
        load_address=0x801E0000,
        section_placements={
            "start": [SectionPlacement(0x801E1C20, ".rodata", 0x801E1000, 0x40)]
        },
    )
    monkeypatch.setattr(script, "load_target_manifest", lambda *a, **k: manifest)
    monkeypatch.setattr(
        script.target_map,
        "load_target",
        lambda *a, **k: SimpleNamespace(reviewed_code=[unit]),
    )
    monkeypatch.setattr(script, "unit_state", lambda _: state)
    monkeypatch.setattr(
        script, "parse_splat_layout", lambda *a: SimpleNamespace(image_base=0x801E0000)
    )
    return script.prepare_link(root, _LINK_TARGET)


def test_a_unit_goes_from_wrapper_to_object_on_one_splat_script(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    (tmp_path / CONFIG / _LINK_TARGET).mkdir(parents=True)
    (tmp_path / CONFIG / _LINK_TARGET / "splat.yaml").write_text("", encoding="utf-8")
    linker = tmp_path / BUILD / ASM / _LINK_TARGET / "linker.ld"
    linker.parent.mkdir(parents=True)
    linker.write_text(_LINK_SPLAT, encoding="utf-8")

    placed = _prepare_link(tmp_path, monkeypatch, "non_exact")
    assert _LINK_WRAPPER in placed.text
    assert "func_801E1C20.c.o(.rodata)" not in placed.text
    assert linker.read_text(encoding="utf-8") == _LINK_SPLAT

    matched = _prepare_link(tmp_path, monkeypatch, "exact")
    assert "func_801E1C20.c.o(.rodata)" in matched.text
    assert _LINK_WRAPPER not in matched.text


# --- test_disc.py ---


def manifest_for(folder: Path, track: Path) -> dict:
    payload = (folder / "A/B.BIN").read_bytes()
    text = disc.render(
        title="Game",
        region="NTSC-U",
        serial="SLUS-00001",
        redump="Game (USA)",
        cue=("Game.cue", disc.digest_file(track)),
        tracks=[(1, track.name, "MODE2/2352", disc.digest_file(track))],
        files=[("A/B.BIN", 24, len(payload), hashlib.sha1(payload).hexdigest())],
    )
    return tomllib.loads(text)


def test_a_rendered_manifest_reads_back_and_names_each_mismatch(tmp_path: Path) -> None:
    (tmp_path / "A").mkdir()
    (tmp_path / "A/B.BIN").write_bytes(b"data")
    track = tmp_path / "Game (Track 1).bin"
    track.write_bytes(b"track")
    data = manifest_for(tmp_path, track)
    assert data["disc"]["serial"] == "SLUS-00001"
    assert disc.verify_tracks(data, [track]) == []
    assert disc.verify_files(data, tmp_path) == []
    (tmp_path / "A/B.BIN").write_bytes(b"DATA")
    track.write_bytes(b"other")
    assert disc.verify_files(data, tmp_path) == ["A/B.BIN: SHA-1 differs"]
    assert disc.verify_tracks(data, [track]) == [
        f"{track.name}: SHA-1 {hashlib.sha1(b'other').hexdigest()}, expected "
        f"{hashlib.sha1(b'track').hexdigest()}"
    ]
    (tmp_path / "A/B.BIN").unlink()
    assert disc.verify_files(data, tmp_path) == ["A/B.BIN: missing"]


def test_data_track_extracts_files_and_mixed_mode_str(tmp_path: Path) -> None:
    sector = bytearray(disc_image.RAW_SIZE)
    sector[15] = 2
    sector[16:24] = b"sub head"
    sector[24:31] = b"payload"
    track = tmp_path / "track.bin"
    track.write_bytes(sector * 2)
    manifest = {
        "iso": {
            "files": [
                {"path": "DATA.BIN", "lba": 0, "size": 7},
                {"path": "VIDEO.STR", "lba": 1, "size": disc_image.XA_SIZE},
            ]
        },
    }
    folder = tmp_path / "files"
    disc_image.extract_files(manifest, track, folder)
    assert (folder / "DATA.BIN").read_bytes() == b"payload"
    assert (folder / "VIDEO.STR").read_bytes() == sector[16:]


def test_patch_reseals_the_changed_sector(tmp_path: Path) -> None:
    sector = bytearray(disc_image.RAW_SIZE)
    sector[1:11] = b"\xff" * 10
    sector[12:16] = b"\x01\x02\x03\x02"
    track = tmp_path / "track.bin"
    track.write_bytes(sector * 2)
    payload = tmp_path / "replacement.bin"
    payload.write_bytes(b"patched!")
    manifest = {"iso": {"files": [{"path": "DATA.BIN", "lba": 1, "size": 8}]}}
    disc_image.patch_files(manifest, track, {"DATA.BIN": payload})
    got = track.read_bytes()
    assert got[: disc_image.RAW_SIZE] == sector
    # Produced by the upstream psx-formats sector::seal using the same synthetic input.
    assert hashlib.sha256(got[disc_image.RAW_SIZE :]).hexdigest() == (
        "d8bace6199a91845759a0ef746b930a45b58656bd2ee372930cf28045249193d"
    )


def test_disc_set_keeps_the_cue_track_name_for_a_symlink(tmp_path: Path) -> None:
    source = tmp_path / "stored.bin"
    source.write_bytes(b"data")
    track = tmp_path / "Track 1.bin"
    track.symlink_to(source)
    cue = tmp_path / "Game.cue"
    cue.write_text('FILE "Track 1.bin" BINARY\n')
    assert disc.disc_set(tmp_path) == (cue, [track])


# --- test_symbols.py ---


def table(tmp_path: Path, body: str) -> Path:
    (tmp_path / "config/exe/a").mkdir(parents=True)
    (tmp_path / "config/exe/a/splat.yaml").write_text("name: a\n")
    put_symbols(tmp_path, body)
    return tmp_path


@pytest.mark.parametrize(
    "body, fix",
    [
        (
            '["exe/a"]\nA = { addr = 0x10, size = 0x10 }\nB = { addr = 0x14 }\n',
            "overlaps A",
        ),
        ('["exe/b"]\nA = { addr = 0x10 }\n', "names no target"),
    ],
)
def test_a_bad_row_names_the_row_and_the_fix(
    tmp_path: Path, body: str, fix: str
) -> None:
    with pytest.raises(LinkError, match=fix):
        symbols.load(table(tmp_path, body))


def maps(tmp_path: Path, **files: str) -> list[str]:
    (tmp_path / "build/symbols").mkdir(parents=True)
    for name, text in files.items():
        (tmp_path / f"build/symbols/{name}.link").write_text(text)
    return [f"build/symbols/{name}.link" for name in files]


def scan(*needed: str) -> Scan:
    return Scan(frozenset(), {name: "x.o" for name in needed})


def test_resolve_fails_for_an_unknown_name_and_for_two_addresses(
    tmp_path: Path,
) -> None:
    listed = maps(tmp_path, **{"exe+a": "g_Two 0x10\n", "exe+b": "g_Two 0x20\n"})
    with pytest.raises(LinkError, match=r"g_Two .* 2 addresses"):
        symbols.resolve(tmp_path, "exe/a", listed, scan("g_Two"), frozenset(), {})
    with pytest.raises(LinkError, match="g_Nope .* no address"):
        symbols.resolve(tmp_path, "exe/a", listed, scan("g_Nope"), frozenset(), {})


def test_a_draft_takes_the_image_own_row_when_a_resident_image_shares_the_name(
    tmp_path: Path,
) -> None:
    listed = maps(tmp_path, **{"exe+a": "g_Two 0x10\n", "exe+b": "g_Two 0x20\n"})
    found = symbols.resolve(
        tmp_path, "exe/a", listed, scan("g_Two"), frozenset(), {}, partial=True
    )
    assert found == {"g_Two": 0x10}


def test_own_rows_are_proven_against_the_linked_address(tmp_path: Path) -> None:
    (tmp_path / "build/symbols").mkdir(parents=True)
    (tmp_path / "build/symbols/exe+a.link").write_text(
        "g_One 0x80100000\ng_Two 0x80100004\n"
    )
    maps = ["build/symbols/exe+a.link"]
    lines = symbols.own_checks(tmp_path, "exe/a", maps, frozenset({"g_One", "g_Other"}))
    assert len(lines) == 1
    assert lines[0].startswith("ASSERT(g_One == 0x80100000,")
    linked = tmp_path / "a.map"
    linked.write_text(
        " .text          0x80100000        0x10 src+a.c.o\n"
        "                0x80100000                g_One\n"
        "                0x80100008                g_Two\n"
    )
    [message] = symbols.explain(tmp_path, "exe/a", linked)
    assert "g_Two" in message
    assert "0x80100004" in message
    assert "0x80100008" in message


def test_merge_driver_unions_rows_in_address_order(tmp_path) -> None:
    from build import merge_symbols

    def write(name: str, *rows: str) -> str:
        path = tmp_path / name
        path.write_text('["a/00"]\n' + "".join(f"{row}\n" for row in rows))
        return str(path)

    one, two, three = (
        f"{n} = {{ addr = 0x{a} }}"
        for n, a in (("One", "10"), ("Two", "20"), ("Three", "30"))
    )
    base = write("base", one)
    ours = write("ours", one, three)
    assert merge_symbols.main(base, ours, write("theirs", one, two)) == 0
    assert (tmp_path / "ours").read_text() == f'["a/00"]\n{one}\n{two}\n{three}\n'


def test_link_symbols_build_all_skips_unchanged_targets(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    from build import link_symbols

    root = tmp_path / "root"
    build = tmp_path / "build"
    root.mkdir()
    build.mkdir()
    stamps = {"a": "stamp-a", "b": "stamp-b"}
    calls: list[str] = []

    def fake_job(job):
        target = job[2]
        calls.append(target)
        return target, stamps[target], f"script {target}\n"

    class SequentialPool:
        def __init__(self, *args, **kwargs):
            pass

        def __enter__(self):
            return self

        def __exit__(self, *args):
            pass

        def map(self, function, items, chunksize=1):
            return [function(item) for item in items]

    monkeypatch.setattr(
        link_symbols, "_stamp", lambda _root, _build, target: stamps[target]
    )
    monkeypatch.setattr(link_symbols, "_job", fake_job)
    monkeypatch.setattr("concurrent.futures.ProcessPoolExecutor", SequentialPool)
    assert link_symbols.build_all(root, build, ["a", "b"]) == 0
    assert calls == ["a", "b"]
    assert (build / "a.syms.ld").read_text() == "script a\n"
    assert (build / "b.syms.ld").read_text() == "script b\n"
    assert link_symbols.build_all(root, build, ["a", "b"]) == 0
    assert calls == ["a", "b"]
    stamps["a"] = "stamp-a2"
    assert link_symbols.build_all(root, build, ["a", "b"]) == 0
    assert calls == ["a", "b", "a"]


def test_overlaps_reports_real_overlap_behind_covering_alias() -> None:
    from bof3.symbols import Entry, overlaps

    entries = [
        Entry("g_First", 0x80100000, size=0x20),
        Entry("g_Alias", 0x80100000, size=0x40, alias=True),
        Entry("g_Second", 0x80100010, size=0x10),
    ]
    problems = overlaps("exe/a", entries)
    assert len(problems) == 1
    assert "g_Second" in problems[0]
    assert "g_First" in problems[0]


# --- test_splat.py ---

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
        "      - [0x6, .data, engine/sound/SND_Init]\n"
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
        "      - [0x6, .data, sound/SND_Init]",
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


def _put(root: Path, rel: str, text: str) -> Path:
    path = root / rel
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")
    return path


def _cache_repo(tmp_path: Path) -> tuple[Path, TargetManifest]:
    """A minimal tree with two targets; ``exe/a`` links against no other target."""
    for target in ("a", "b"):
        _put(
            tmp_path,
            f"config/exe/{target}/splat.yaml",
            f"sha1: 00\nsymbol_owners:\n  - exe/{target}\nsegments: []\n",
        )
        _put(tmp_path, f"config/symbols/exe+{target}.toml", f'["exe/{target}"]\n')
        _put(tmp_path, f"build/symbols/exe+{target}.splat", "A = 0x80010000;\n")
        _put(tmp_path, f"build/symbols/exe+{target}.link", "A 0x80010000\n")
    _put(tmp_path, "config/link.toml", "resident = []\n")
    _put(tmp_path, "build/asm/exe/a/linker.ld", "LINKER\n")
    _put(tmp_path, "build/asm/exe/a/.splat.stamp", "stamp\n")
    _put(tmp_path, "build/bin/exe/a.bin", "payload-a\n")
    _put(tmp_path, "build/disc/SLUS_004.22", "disc-a\n")
    _put(tmp_path, "src/test/a.c", "void a(void) {}\n")
    manifest = TargetManifest(
        id=TargetId("exe/a", "exe/a"),
        disc_id="SLUS_004.22",
        type="executable",
        source_dir="src/test",
        binary="build/bin/exe/a.bin",
        splat="config/exe/a/splat.yaml",
        load_address=0x80010000,
    )
    return tmp_path, manifest


def _key(root: Path, manifest: TargetManifest, extra: tuple[str, ...] = ()) -> str:
    return split._target_key(root, "exe/a", manifest, "global", split._Digests(), extra)


def _changed(root: Path, rel: str, text: str) -> str:
    """Overwrite ``rel`` with ``text`` and return its previous content."""
    path = root / rel
    previous = path.read_text(encoding="utf-8")
    path.write_text(text, encoding="utf-8")
    return previous


def test_cache_key_tracks_own_symbol_file_only(tmp_path: Path) -> None:
    root, manifest = _cache_repo(tmp_path)
    before = _key(root, manifest)
    assert _key(root, manifest) == before
    previous = _changed(root, "config/symbols/exe+b.toml", '["exe/b"]\nB = {}\n')
    assert _key(root, manifest) == before  # another target's table is not an input
    (root / "config/symbols/exe+b.toml").write_text(previous, encoding="utf-8")
    previous = _changed(root, "config/symbols/exe+a.toml", '["exe/a"]\nA = {}\n')
    assert _key(root, manifest) != before
    (root / "config/symbols/exe+a.toml").write_text(previous, encoding="utf-8")
    assert _key(root, manifest) == before


def test_cache_key_tracks_layout_linker_payload_disc_source_and_extra(
    tmp_path: Path,
) -> None:
    root, manifest = _cache_repo(tmp_path)
    _put(root, "src/other/part.inc.c", "/* included */\n")
    before = _key(root, manifest, ("src/other/part.inc.c",))
    for rel, text in (
        (
            "config/exe/a/splat.yaml",
            "sha1: 00\n# a comment is still a new layout file\n",
        ),
        ("build/asm/exe/a/linker.ld", "LINKER CHANGED\n"),
        ("build/bin/exe/a.bin", "payload-b\n"),
        ("build/disc/SLUS_004.22", "disc-b\n"),
        ("src/test/a.c", "void a(void) {}\n/* changed */\n"),
        ("src/other/part.inc.c", "/* changed */\n"),
    ):
        previous = _changed(root, rel, text)
        assert _key(root, manifest, ("src/other/part.inc.c",)) != before, rel
        (root / rel).write_text(previous, encoding="utf-8")
        assert _key(root, manifest, ("src/other/part.inc.c",)) == before, rel


def test_disc_rel_names_the_file_a_missing_binary_is_derived_from() -> None:
    executable = TargetManifest(
        id=TargetId("exe/slus_004_22", "SLUS_004.22"),
        disc_id="SLUS_004.22",
        type="executable",
        source_dir="src/engine/slus",
        binary="build/bin/exe/slus_004_22.bin",
        splat="config/exe/slus_004_22/splat.yaml",
        load_address=0x80096800,
    )
    emi = TargetManifest(
        id=TargetId("emi/battle/battle/03", "BIN/BATTLE/BATTLE.EMI#3"),
        disc_id="BIN/BATTLE/BATTLE.EMI#3",
        type="emi",
        source_dir="src/overlays/battle/battle/03",
        binary="build/bin/emi/battle/battle/03.bin",
        splat="config/emi/battle/battle/03/splat.yaml",
        load_address=0x801D0C00,
    )
    assert split._disc_rel(executable) == "build/disc/SLUS_004.22"
    assert split._disc_rel(emi) == "build/disc/BIN/BATTLE/BATTLE/3.bin"


def test_load_cache_rejects_missing_corrupt_and_foreign_files(tmp_path: Path) -> None:
    cache = tmp_path / split.CACHE_PATH
    assert split._load_cache(tmp_path) is None
    cache.parent.mkdir(parents=True)
    cache.write_text("{ not json", encoding="utf-8")
    assert split._load_cache(tmp_path) is None
    cache.write_text(
        json.dumps({"format": split.CACHE_FORMAT + 999, "targets": {}}),
        encoding="utf-8",
    )
    assert split._load_cache(tmp_path) is None
    cache.write_text(
        json.dumps({"format": split.CACHE_FORMAT, "targets": {}}), encoding="utf-8"
    )
    assert split._load_cache(tmp_path) == {"format": split.CACHE_FORMAT, "targets": {}}


def test_global_key_tracks_tool_and_header_edits(tmp_path: Path) -> None:
    _put(tmp_path, "tools/harness/tool.py", "X = 1\n")
    _put(tmp_path, "include/thing.h", "/* one */\n")
    before = split._global_key(tmp_path, split._Digests())
    assert split._global_key(tmp_path, split._Digests()) == before
    previous = _changed(tmp_path, "tools/harness/tool.py", "X = 2\n")
    assert split._global_key(tmp_path, split._Digests()) != before
    (tmp_path / "tools/harness/tool.py").write_text(previous, encoding="utf-8")
    assert split._global_key(tmp_path, split._Digests()) == before
    _changed(tmp_path, "include/thing.h", "/* two */\n")
    assert split._global_key(tmp_path, split._Digests()) != before


def test_outputs_match_detects_tampering_and_unsafe_paths(tmp_path: Path) -> None:
    _put(tmp_path, "build/ld/exe+a.ld", "script\n")
    digests = split._Digests()
    outputs = {"build/ld/exe+a.ld": digests.get(tmp_path, "build/ld/exe+a.ld")}
    assert split._outputs_match(tmp_path, outputs, digests)
    _put(tmp_path, "build/ld/exe+a.ld", "tampered\n")
    assert not split._outputs_match(tmp_path, outputs, split._Digests())
    assert not split._outputs_match(tmp_path, {"../outside": "00"}, split._Digests())
    assert not split._outputs_match(tmp_path, ["build/ld/exe+a.ld"], split._Digests())


def test_cached_done_rejects_malformed_entries() -> None:
    good = {
        "key": "abc",
        "rows": ["target\texe/a"],
        "sources": [],
        "inputs": [],
        "outputs": {},
    }
    assert split._cached_done(good) is not None
    assert split._cached_done({**good, "inputs": ["../evil"]}) is None
    assert split._cached_done({**good, "rows": [1]}) is None
    assert split._cached_done({"rows": []}) is None
    assert split._cached_done("nope") is None


def test_extra_inputs_record_uncovered_includes_but_not_headers(tmp_path: Path) -> None:
    root, manifest = _cache_repo(tmp_path)
    _put(root, "src/other/part.inc.c", "/* included */\n")
    _put(root, "src/test/a.h", "/* header */\n")
    _changed(
        root,
        "src/test/a.c",
        '#include "../other/part.inc.c"\n#include "a.h"\nvoid a(void) {}\n',
    )
    rows = ("c\tobj\tsrc/test/a.c\tbuild/asm/exe/a",)
    extra = split._extra_inputs(root, manifest, rows)
    assert "src/other/part.inc.c" in extra
    assert "src/test/a.h" not in extra  # headers are in the global key
    assert "src/test/a.c" not in extra  # the folder listing already fingerprints it


# --- test_match_sh.py ---

SCRIPT = Path(__file__).resolve().parents[1] / "match.sh"
TARGET = "emi/test/test/00"
LD_NAME = f"{TARGET.replace('/', '+')}.ld"
ADDRESS = "80000000"

MATCH_ASM = """\
.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

nonmatching func_80000000, 0x4

glabel func_80000000
    /* 0 80000000 00000000 */  nop
endlabel func_80000000
"""

# A draft whose guard the image build does not enable: the definition carries no
# NON_MATCHING marker, so match.sh builds the ordinary object and the split assembly
# supplies the function.
SOURCE = """\
#ifdef NON_MATCHING
s32 func_80000000(void) {
    return 0;
}
#else
INCLUDE_ASM(func_80000000);
#endif
"""

NINJA = """\
#!/bin/sh
dir=.
target=
while [ $# -gt 0 ]; do
    case $1 in
    -C) dir=$2; shift 2 ;;
    -t) exit 0 ;;
    *) target=$1; shift ;;
    esac
done
[ -n "$target" ] || exit 0
mkdir -p "$dir/$(dirname "$target")"
printf x >"$dir/$target"
"""

NM = """\
#!/bin/sh
printf '00000000 00000004 T func_80000000\\n'
printf '00000000 00000004 T func_80000000.NON_MATCHING\\n'
"""


def make_repo(tmp_path: Path) -> Path:
    repo = tmp_path / "repo"
    (repo / "tools").mkdir(parents=True)
    shutil.copy(SCRIPT, repo / "tools" / "match.sh")
    # sec_row resolves row owners with the repo's own source_stem rule.
    (repo / "tools" / "bof3").symlink_to(
        SCRIPT.parent / "bof3", target_is_directory=True
    )
    (repo / "tools" / "harness").symlink_to(
        SCRIPT.parent / "harness", target_is_directory=True
    )
    (repo / "config" / TARGET).mkdir(parents=True)
    payload = repo / "build" / "bin" / f"{TARGET}.bin"
    payload.parent.mkdir(parents=True)
    payload.write_bytes(b"\0" * 4)
    (repo / "build" / "cmake").mkdir()
    (repo / "build" / "cmake" / "build.ninja").write_text("")
    (repo / "build" / "ld").mkdir()
    (repo / "build" / "ld" / LD_NAME).write_text(
        "  src+overlays+test+test+00+C.c.o(.text);\n"
    )
    (repo / "build/asm" / TARGET).mkdir(parents=True)
    (repo / "build/asm" / TARGET / "C.s").write_text(MATCH_ASM)
    (repo / "src" / "overlays" / "test" / "test" / "00").mkdir(parents=True)
    (repo / "src" / "overlays" / "test" / "test" / "00" / "C.c").write_text(SOURCE)
    binutils = repo / "bin" / "internal" / "binutils"
    binutils.mkdir(parents=True)
    write_exe(binutils / "nm", NM)
    write_exe(binutils / "objdump", "#!/bin/sh\nexit 0\n")
    write_exe(binutils / "ld", "#!/bin/sh\nexit 0\n")
    write_exe(binutils / "objcopy", "#!/bin/sh\nexit 0\n")
    fakebin = repo / "fakebin"
    fakebin.mkdir()
    write_exe(fakebin / "ninja", NINJA)
    return repo


def write_exe(path: Path, text: str) -> None:
    path.write_text(text)
    path.chmod(0o755)


def run(repo: Path, **options: str) -> subprocess.CompletedProcess:
    env = dict(
        os.environ,
        **options,
        BUILD_DIR="build/cmake",
        PATH=f"{repo / 'fakebin'}:{os.environ['PATH']}",
    )
    return subprocess.run(
        ["sh", "tools/match.sh", f"{TARGET}@0x{ADDRESS}"],
        cwd=repo,
        env=env,
        capture_output=True,
        text=True,
        check=False,
    )


def test_a_function_from_the_split_assembly_never_matches(tmp_path: Path) -> None:
    result = run(make_repo(tmp_path))
    assert result.returncode == 2
    assert "still INCLUDE_ASM" in result.stderr


MATCH_SPLAT = """\
segments:
  - name: main
    start: 0x0
    vram: 0x80000000
    subsegments:
      - [0x40, .rodata, C]
      - [0x80, c, C]
"""

LINK_SCRIPT = """\
    .main 0x80000000 : AT(0) SUBALIGN(4)
        src+overlays+test+test+00+C.c.o(.text);
        src+overlays+test+test+00+C.c.o(.rodata);
"""

OBJDUMP = """\
#!/bin/sh
case " $* " in
*" -r "*) printf '00000000 R_MIPS_HI16       %s\\n' "$RELOC_TARGET" ;;
esac
"""

# Records the partial link script; objcopy writes the zero word that equals the retail bytes.
LD = '#!/bin/sh\nwhile [ $# -gt 0 ]; do [ "$1" != -T ] || cp "$2" linkscript.ld; shift; done\n'
OBJCOPY = "#!/bin/sh\nfor a; do out=$a; done\nprintf '\\0\\0\\0\\0' >\"$out\"\n"
PYTHON = (
    '#!/bin/sh\nif [ "$1" = tools/build/link_symbols.py ]; then\n'
    '\twhile [ $# -gt 0 ]; do [ "$1" != --output ] || : >"$2"; shift; done\n'
    '\texit 0\nfi\nexec python3 "$@"\n'
)


def rodata_repo(tmp_path: Path) -> Path:
    repo = make_repo(tmp_path)
    (repo / "config" / TARGET / "splat.yaml").write_text(MATCH_SPLAT)
    (repo / "build" / "ld" / LD_NAME).write_text(LINK_SCRIPT)
    binutils = repo / "bin" / "internal" / "binutils"
    write_exe(
        binutils / "nm", "#!/bin/sh\nprintf '00000000 00000004 T func_80000000\\n'\n"
    )
    write_exe(binutils / "objdump", OBJDUMP)
    write_exe(binutils / "ld", LD)
    write_exe(binutils / "objcopy", OBJCOPY)
    (repo / ".venv" / "bin").mkdir(parents=True)
    write_exe(repo / ".venv" / "bin" / "python", PYTHON)
    return repo


def test_the_units_own_rodata_links_at_its_retail_address(tmp_path: Path) -> None:
    repo = rodata_repo(tmp_path)
    result = run(repo, RELOC_TARGET=".rodata")
    assert result.returncode == 0, result.stderr
    assert (
        ".rodata 0x80000040 (NOLOAD) : SUBALIGN(4)"
        in (repo / "linkscript.ld").read_text()
    )


def test_the_units_own_data_links_at_its_row_or_is_not_covered(tmp_path: Path) -> None:
    repo = rodata_repo(tmp_path)
    result = run(repo, RELOC_TARGET=".data")
    assert result.returncode == 2
    assert "not covered" in result.stderr

    (repo / "config" / TARGET / "splat.yaml").write_text(
        MATCH_SPLAT + "      - [0xC0, .data, C]\n"
    )
    (repo / "build" / "ld" / LD_NAME).write_text(
        LINK_SCRIPT + "        src+overlays+test+test+00+C.c.o(.data);\n"
    )
    result = run(repo, RELOC_TARGET=".data")
    assert result.returncode == 0, result.stderr
    assert (
        ".data 0x800000C0 (NOLOAD) : SUBALIGN(4)"
        in (repo / "linkscript.ld").read_text()
    )


QUALIFIED_LD = """\
    .main 0x80000000 : AT(0) SUBALIGN(4)
        src+engine+area+map+C.c.o(.text);
        src+engine+area+map+C.c.o(.rodata);
"""


def qualified_repo(tmp_path: Path) -> Path:
    """A repo whose unit lives outside the image folder, in engine/area/map."""
    repo = rodata_repo(tmp_path)
    (repo / "src" / "engine" / "area" / "map").mkdir(parents=True)
    (repo / "src" / "engine" / "area" / "map" / "C.c").write_text(SOURCE)
    (repo / "build" / "ld" / LD_NAME).write_text(QUALIFIED_LD)
    return repo


def test_a_qualified_row_matches_its_unit(tmp_path: Path) -> None:
    repo = qualified_repo(tmp_path)
    (repo / "config" / TARGET / "splat.yaml").write_text(
        MATCH_SPLAT.replace(".rodata, C]", ".rodata, engine/area/map/C]")
    )
    result = run(repo, RELOC_TARGET=".rodata")
    assert result.returncode == 0, result.stderr
    assert (
        ".rodata 0x80000040 (NOLOAD) : SUBALIGN(4)"
        in (repo / "linkscript.ld").read_text()
    )


def test_a_bare_row_does_not_match_a_same_basename_in_another_folder(
    tmp_path: Path,
) -> None:
    repo = qualified_repo(tmp_path)
    result = run(repo, RELOC_TARGET=".rodata")
    assert result.returncode == 0, result.stderr
    text = (repo / "linkscript.ld").read_text()
    assert ".rodata 0x10 (NOLOAD)" in text
    assert "0x80000040" not in text


def test_duplicate_qualified_rows_are_rejected(tmp_path: Path) -> None:
    repo = qualified_repo(tmp_path)
    (repo / "config" / TARGET / "splat.yaml").write_text(
        MATCH_SPLAT.replace(".rodata, C]", ".rodata, engine/area/map/C]")
        + "      - [0x80, .rodata, engine/area/map/C]\n"
    )
    result = run(repo, RELOC_TARGET=".rodata")
    assert result.returncode == 2
    assert "several .rodata rows" in result.stderr
