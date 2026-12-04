"""The function index cache: status projection and invalidation."""

import gzip
import json
import os
from pathlib import Path

import pytest

from bof3.errors import MissingInputError
from bof3.source import index
from bof3.source.index import load_index

ROWS = [
    {
        "name": "a_asm",
        "addr": 0x80000000,
        "size": 4,
        "words": "00000000",
        "status": "ASM",
        "src": "a.c",
        "image": "t/a",
    },
    {
        "name": "a_c",
        "addr": 0x80000100,
        "size": 4,
        "words": "00000000",
        "status": "C",
        "src": None,
        "image": "t/a",
    },
]


def tree(tmp_path: Path, names: list[str]) -> Path:
    """A root with empty images under ``build/meson``."""
    (tmp_path / "build/meson").mkdir(parents=True)
    for name in names:
        (tmp_path / "build/meson" / name).write_bytes(b"")
    return tmp_path


def stub(monkeypatch, rows: list[dict]) -> list[str]:
    """Replace the image reader; return the list of images it was asked for."""
    calls: list[str] = []

    def fake(root: Path, elf: Path) -> list[dict]:
        calls.append(elf.name)
        return rows

    monkeypatch.setattr(index, "_one_image", fake)
    return calls


def stub_named(monkeypatch) -> None:
    """Replace the image reader; each image returns its own named row."""

    def fake(root: Path, elf: Path) -> list[dict]:
        row = {**ROWS[0], "name": elf.stem, "image": f"t/{elf.stem}"}
        return [row]

    monkeypatch.setattr(index, "_one_image", fake)


def test_statuses_projection_keeps_order_and_fields(monkeypatch, tmp_path) -> None:
    root = tree(tmp_path, ["a+00.elf", "b+01.elf"])
    calls = stub(monkeypatch, ROWS)
    full = load_index(root)
    assert [f.ref for f in full] == ["t/a@0x80000000", "t/a@0x80000100"] * 2
    asm = load_index(root, statuses={"ASM"})
    assert [f.name for f in asm] == ["a_asm", "a_asm"]
    assert asm[0].words == (0,) and asm[0].sha1 == full[0].sha1
    assert len(calls) == 2  # one build serves both loads


def test_changed_elf_rebuilds(monkeypatch, tmp_path) -> None:
    root = tree(tmp_path, ["a+00.elf"])
    calls = stub(monkeypatch, ROWS)
    load_index(root)
    os.utime(root / "build/meson/a+00.elf", ns=(1, 1_000_000_000))
    load_index(root)
    assert calls == ["a+00.elf", "a+00.elf"]


def test_removed_elf_rebuilds(monkeypatch, tmp_path) -> None:
    root = tree(tmp_path, ["a+00.elf", "b+01.elf"])
    stub_named(monkeypatch)
    assert [f.name for f in load_index(root)] == ["a+00", "b+01"]
    (root / "build/meson/b+01.elf").unlink()
    assert [f.name for f in load_index(root)] == ["a+00"]
    (root / "build/meson/c+02.elf").write_bytes(b"")
    assert [f.name for f in load_index(root)] == ["a+00", "c+02"]


def test_rebuild_flag_forces_a_new_build(monkeypatch, tmp_path) -> None:
    root = tree(tmp_path, ["a+00.elf"])
    calls = stub(monkeypatch, ROWS)
    load_index(root)
    load_index(root, rebuild=True)
    assert len(calls) == 2


def test_unreadable_cache_rebuilds(monkeypatch, tmp_path) -> None:
    root = tree(tmp_path, ["a+00.elf"])
    calls = stub(monkeypatch, ROWS)
    load_index(root)
    (root / index.CACHE).write_bytes(b"not a gzip file")
    funcs = load_index(root)
    assert [f.name for f in funcs] == ["a_asm", "a_c"]
    assert len(calls) == 2


def test_truncated_cache_rebuilds(monkeypatch, tmp_path) -> None:
    root = tree(tmp_path, ["a+00.elf"])
    calls = stub(monkeypatch, ROWS)
    load_index(root)
    cache = root / index.CACHE
    cache.write_bytes(cache.read_bytes()[:-8])
    assert [f.name for f in load_index(root)] == ["a_asm", "a_c"]
    assert len(calls) == 2
    assert [f.name for f in load_index(root)] == ["a_asm", "a_c"]
    assert len(calls) == 2  # the rebuilt cache reads back


def test_foreign_cache_format_rebuilds(monkeypatch, tmp_path) -> None:
    root = tree(tmp_path, ["a+00.elf"])
    calls = stub(monkeypatch, ROWS)
    with gzip.open(root / index.CACHE, "wt", encoding="utf-8") as out:
        json.dump(ROWS, out)
    assert [f.name for f in load_index(root)] == ["a_asm", "a_c"]
    assert len(calls) == 1
    assert [f.name for f in load_index(root)] == ["a_asm", "a_c"]
    assert len(calls) == 1  # the rebuilt cache reads back without a new build


def test_no_images_raises(tmp_path) -> None:
    with pytest.raises(MissingInputError):
        load_index(tmp_path)
