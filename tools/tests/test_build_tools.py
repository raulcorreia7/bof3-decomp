"""Consolidated unit tests for build, split, link-script, archive, and cache tools."""

from __future__ import annotations

import sys
from collections import Counter
from pathlib import Path
from struct import pack
from types import SimpleNamespace

import pytest

from bof3.core.paths import ASM, BUILD, CONFIG, ROOT
from bof3.emi import archive
from bof3.resolve.manifests import SectionPlacement
from build import array_sizes, message_ids
from harness import direct
from harness import link_script as script
from harness.splat import _clean_asm_tree, _extract_functions, _flatten_asm_tree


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


def test_array_size_baseline_counts_repeated_names(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    baseline = tmp_path / "baseline"
    baseline.write_text("test.c:data\n")
    monkeypatch.setattr(array_sizes, "BASELINE", baseline)
    monkeypatch.setattr("sys.argv", ["array_sizes.py"])
    for count, expected in [(0, 1), (1, 0), (2, 1)]:
        monkeypatch.setattr(
            array_sizes, "scan", lambda n=count: Counter({"test.c:data": n})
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
