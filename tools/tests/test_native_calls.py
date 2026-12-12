"""Compile callers with retail-only argument or return conventions against host declarations."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers


@pytest.fixture(scope="module")
def host_headers(tmp_path_factory: pytest.TempPathFactory) -> Path:
    return emit_host_psyq_headers(ROOT, tmp_path_factory.mktemp("psyq"))


@pytest.mark.skipif(not shutil.which("gcc"), reason="gcc not installed")
@pytest.mark.parametrize(
    "source",
    [
        "engine/actor/task/actor_screen_sprite.c",
        "engine/actor/task/actor_turn_random.c",
        "engine/area/map/area_scroll_route.c",
        "overlays/area/area052/13/area052_13.c",
        "overlays/area/area067/14/area067_14.c",
        "overlays/area/area086/13/area086_13.c",
        "overlays/area/area108/14/area108_14.c",
        "overlays/area/area148/13/area_lift_beam.c",
        "overlays/area/area150/13/area150_13.c",
        "overlays/area/area170/13/area170_13.c",
        "overlays/area/area172/13/area172_13.c",
        "overlays/area/area193/13/area193_13.c",
    ],
)
def test_native_call_types(source: str, host_headers: Path) -> None:
    unit = ROOT / "src" / source
    result = subprocess.run(
        [
            "gcc",
            "-std=gnu89",
            "-funsigned-char",
            "-DTARGET_PSX=0",
            "-DLANGUAGE_C",
            "-D_LANGUAGE_C",
            "-Isrc",
            "-Iinclude",
            f"-I{unit.parent}",
            "-isystem",
            str(host_headers),
            "-Wcast-function-type",
            "-Werror",
            "-fsyntax-only",
            str(unit),
        ],
        cwd=ROOT,
        text=True,
        capture_output=True,
        check=False,
    )
    assert result.returncode == 0, result.stderr
