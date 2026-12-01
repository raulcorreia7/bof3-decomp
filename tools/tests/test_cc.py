from __future__ import annotations

from pathlib import Path

from bof3.resolve.ids import asm_dir

ROOT = Path(__file__).resolve().parents[2]


def test_authored_assembly_selects_the_hand_folder(tmp_path: Path) -> None:
    hand = tmp_path / "asm/exe/slus_004_22/hand"
    hand.mkdir(parents=True)
    (hand / "a.s").write_text("")
    assert (
        asm_dir(tmp_path / "src/engine/slus/a.c", tmp_path)
        == "asm/exe/slus_004_22/hand"
    )
    assert (
        asm_dir(tmp_path / "src/engine/slus/b.c", tmp_path)
        == "build/asm/exe/slus_004_22"
    )
