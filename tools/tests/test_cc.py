"""Tests for tools/harness/cc.py (hand-asm selection, compile cache keys/hits, lock cleanup)."""

from __future__ import annotations

import os
from pathlib import Path

import pytest

from bof3.resolve.ids import asm_dir
from harness import cc

NEEDS_PSX_GCC = pytest.mark.skipif(
    not os.path.isfile(cc.GCC),
    reason="the GCC 2.7.2 PSX toolchain is not installed",
)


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


def _key(tmp_path: Path, *flags: str) -> str | None:
    plan = cc.parse([*flags, "-c", str(tmp_path / "a.c"), "-o", str(tmp_path / "a.o")])
    env = dict(os.environ, GCC_EXEC_PREFIX=cc.GCC_DIR + "/", COMPILER_PATH=cc.GCC_DIR)
    return cc.cache_key(plan, cc.gcc_arguments(plan), env)


@pytest.mark.slow
@NEEDS_PSX_GCC
def test_a_changed_flag_or_header_changes_the_key(tmp_path: Path) -> None:
    (tmp_path / "a.c").write_text('#include "a.h"\nint f(void) { return N; }\n')
    (tmp_path / "a.h").write_text("#define N 1\n")
    first = _key(tmp_path, "-O2")
    assert first and _key(tmp_path, "-O2") == first
    assert _key(tmp_path, "-O1") != first
    assert _key(tmp_path, "-O2", "-DX") != first
    (tmp_path / "a.h").write_text("#define N 2\n")
    assert _key(tmp_path, "-O2") != first


@pytest.mark.slow
@NEEDS_PSX_GCC
def test_a_hit_copies_the_object_and_rewrites_the_depfile(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    monkeypatch.setattr(cc, "CACHE_DIR", str(tmp_path / "cache"))
    monkeypatch.delenv("BOF3_CC_CACHE", raising=False)
    (tmp_path / "a.c").write_text("int f(void) { return 1; }\n")
    args = ["-O2", "-gcoff", "-MMD", "-MP", "-MF", "a.d", "-c", str(tmp_path / "a.c")]
    out = []
    for name in ("cold", "warm"):
        monkeypatch.chdir(tmp_path)
        assert cc.main(["--build-dir", str(tmp_path / name), *args, "-o", "a.o"]) == 0
        out.append(tmp_path / name)
    obj = (out[0] / "a.o").read_bytes()
    assert obj == (out[1] / "a.o").read_bytes()
    assert os.fsencode(cc.ROOT) not in obj
    assert len(list((tmp_path / "cache").glob("*/*.obj"))) == 1
    assert (out[1] / "a.d").read_text().startswith("a.o:")


@pytest.mark.parametrize("status", [0, 1])
def test_a_finished_compile_leaves_no_lock(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, status: int
) -> None:
    cache = tmp_path / "cache"
    monkeypatch.setattr(cc, "CACHE_DIR", str(cache))
    monkeypatch.delenv("BOF3_CC_CACHE", raising=False)
    output = tmp_path / "a.o"

    def compile_one(plan, gcc_args, env, tmp):
        output.write_bytes(b"object")
        return status, []

    monkeypatch.setattr(cc, "cache_key", lambda *_: "ab" + "0" * 38)
    monkeypatch.setattr(cc, "compile_one", compile_one)
    monkeypatch.setattr(cc, "PRUNE_ONE_IN", 10**9)
    plan = {"output": str(output), "depfile": None}
    assert cc.cached_compile(plan, [], {}, str(tmp_path), None) == status
    assert not list(cache.glob("*/*.lock"))
    assert len(list(cache.glob("*/*.obj"))) == (status == 0)
