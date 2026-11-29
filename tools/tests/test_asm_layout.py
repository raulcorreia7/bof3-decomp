from pathlib import Path

from bof3.toolchain.splat import (
    _clean_asm_tree,
    _extract_functions,
    _flatten_asm_tree,
)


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
