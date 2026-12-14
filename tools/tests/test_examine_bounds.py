"""Exercise native Actor_FindExamineRecord bounds when area tile_runs is NULL."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HARNESS = """\
#include <assert.h>
#include <stddef.h>
#include "engine/game/00/game_00.h"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

static Actor actor;
static AreaLoad empty_area;
static AreaLoad valid_area;
GameAreaState g_GameArea;
#undef g_AreaLoads
AreaLoad* const g_AreaLoads[AREA_COUNT] = {&empty_area, &valid_area};
u8 s_RouteStepScratch[32];
s8 D_80181B00[8][2] = {{0, -1}, {1, -1}, {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}};
s8 D_80181B01[16] = {-1, 0, -1, 1, 0, 1, 1, 0, 1, -1, 0, -1, -1, -1, -1, 0};

u32 Script_Request(u8 index) {
    (void)index;
    return 0;
}

int main(void) {
    TileRun run;

    SELF_SET(&actor);
    COORD_INT(actor.pos.x) = 10;
    COORD_FRAC(actor.pos.x) = 0;
    COORD_INT(actor.pos.y) = 10;
    COORD_FRAC(actor.pos.y) = 0;
    actor.direction = 0;
    actor.voice_flags.scene_flag = 0;

    empty_area.tile_runs = NULL;
    empty_area.last_run = 0;
    g_GameArea.area_id = 0;
    assert(Actor_FindExamineRecord() == NULL);

    run.x = 10;
    run.y = 9;
    run.length = 1;
    run.flags = 0;
    valid_area.tile_runs = (u8*)&run;
    valid_area.last_run = 0;
    g_GameArea.area_id = 1;
    assert(Actor_FindExamineRecord() == &run);
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_actor_find_examine_record_null_tile_runs(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path)
    prelude = tmp_path / "scratch.h"
    prelude.write_text(
        "extern __UINTPTR_TYPE__ TestAddress(unsigned long);\n"
        "#define PSX_ADDR(address) TestAddress(address)\n"
    )
    harness = tmp_path / "harness.c"
    harness.write_text(HARNESS)
    exe = tmp_path / "examine-bounds"
    cmd = [
        "gcc",
        "-std=gnu89",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        "-include",
        str(prelude),
        "src/engine/actor/motion/actor_route_request.c",
        str(harness),
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([exe], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr
