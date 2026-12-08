from __future__ import annotations

from pathlib import Path

from bof3.core.io import repo_layout
from build.emit_units import rows


def test_every_row_is_a_committed_c_source_of_its_image() -> None:
    root = repo_layout().root
    found = rows(root)
    assert len(found) > 1000
    for image, source, asm in found:
        assert (Path(root) / source).is_file()
        assert asm and image.split("/")[-1] in asm


def test_the_rows_are_sorted_and_unique() -> None:
    found = rows(repo_layout().root)
    assert found == sorted(set(found), key=lambda r: (r[0], r[1]))
