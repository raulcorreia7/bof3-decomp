from __future__ import annotations

from pathlib import Path
from types import SimpleNamespace

from checks import psx_plain as rows

LISTING = """\
gcc2_compiled.:
\t.def\tfake;\t.scl\t13;\t.endef
Local:
\tjal\tBattle_Known
\tjal\tBattle_Renamed
\tlui\t$4,%hi(g_Table+8)
\tlw\t$2,%lo(g_Table+8)($4)
\tjal\tfunc_800AA8FC
\tli\t$2,0x7fff
\t#nop
 #APP
\tlwc2\t$0, 0( $2 );nop
 #NO_APP
\t.word\tL_Jump
\t.comm\tg_Own,4
"""


def test_the_names_an_instruction_references_are_needed() -> None:
    needed, defined = rows.parse_assembly(LISTING)
    assert needed == {
        "Battle_Known",
        "Battle_Renamed",
        "g_Table",
        "func_800AA8FC",
        "L_Jump",
    }
    assert defined == {"Local", "g_Own"}


def test_a_comment_an_inline_assembly_mnemonic_and_a_number_are_not_names() -> None:
    needed, _ = rows.parse_assembly(LISTING)
    assert not needed & {"nop", "lwc2", "x7fff", "li"}


def test_a_name_without_a_row_is_reported_and_an_address_name_is_not(
    monkeypatch,
) -> None:
    monkeypatch.setattr(
        rows.symbols, "link_owners", lambda root, target: [target, "exe/main"]
    )
    tables = {
        "emi/img/00": [SimpleNamespace(name="Battle_Known")],
        "exe/main": [SimpleNamespace(name="Sdk_Call")],
    }
    monkeypatch.setattr(
        rows.symbols, "target_rows", lambda root, target: tables[target]
    )
    monkeypatch.setattr(
        rows, "read_splat", lambda path: ({}, {"segments": [[0, "asm", "AsmOnly"]]})
    )
    root = Path("/nonexistent")
    units = {
        ("emi/img/00", "src/a.c"): (
            {
                "Battle_Known",
                "Sdk_Call",
                "AsmOnly",
                "Battle_Renamed",
                "func_800AA8FC",
                "Local",
            },
            {"Local"},
        )
    }
    monkeypatch.setattr(Path, "is_file", lambda self: True)
    assert rows.missing_rows(root, units) == [
        ("emi/img/00", "Battle_Renamed", "src/a.c")
    ]


def test_build_units_falls_back_to_units_tsv_without_compile_commands(
    tmp_path: Path,
) -> None:
    (tmp_path / "units.tsv").write_text(
        "emi/img/00\tsrc/overlays/img/00/a.c\tbuild/asm/emi/img/00\n"
        "exe/main\tsrc/b.c\tbuild/asm/exe/main\n",
        encoding="utf-8",
    )
    assert rows.build_units(tmp_path / "compile_commands.json", tmp_path) == [
        ("emi/img/00", "src/overlays/img/00/a.c", ("-Isrc/overlays/img/00",)),
        ("exe/main", "src/b.c", ()),
    ]
