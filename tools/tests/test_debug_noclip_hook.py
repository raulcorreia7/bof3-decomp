"""Verify debug no-clip hook bounds checks, transition preservation, and ABI descriptor."""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HOOK = r"""
int Probe_HookValue(int id, int value, ...);
#define HOOK_VALUE(id, ...) Probe_HookValue(id, __VA_ARGS__)
"""

PROBE = r"""
#include <assert.h>
#include <string.h>
#include "engine/game/00/game_00.h"
#include "hooks/bof3_hook_abi.h"
#include "hooks/mods.h"

GameState g_Game;
SaveData g_SaveData;
Thread g_SysThreads[SYS_THREAD_COUNT];
#undef g_AreaMapBundle
static AreaMapBundle g_AreaMapBundle;
#undef g_RouteSpeedScale
const u8 g_RouteSpeedScale[ROUTE_SPEED_SCALE_COUNT] = {1, 1, 1, 1, 1, 1, 1, 1};
PORT(const) Offset2 g_FacingOffsets[FACING_COUNT];
u16 g_AreaExitSounds[AREA_EXIT_SOUND_COUNT];
AreaCameraMotion g_AreaCameraMotion;

#undef g_ScratchPad
static ScratchPad g_ScratchPad;

static int s_noclip_enabled;
static int s_walk_type;
static int s_height_reads;
static int s_blocked_calls;

int Probe_HookValue(int id, int value, ...) {
    if (id == HOOK_NO_CLIP) {
        return s_noclip_enabled;
    }
    return value;
}

s32 Party_GetWalkType(void) { return (s32)s_walk_type; }
s32 Area_IsStepBlocked(s32 x, s32 y) { (void)x; (void)y; s_blocked_calls++; return 0; }
s32 Area_HeightReadStep(s32 x, s32 y, u8 dir) { (void)x; (void)y; (void)dir; return 0; }
s16 Area_HeightRead(s32 x, s32 y) { (void)x; (void)y; s_height_reads++; return 0; }
void Actor_StageScratchpadCell(void) {}
bool Area_RequestLinkAtCell(s32 x, s32 y) { (void)x; (void)y; return 1; }
s32 Area_CellSetPalette(s32 x, s32 y) { (void)x; (void)y; return 0; }
void SND_SEPlay(u16 id) { (void)id; }
u32 Script_Request(u8 dir) { (void)dir; return 0; }

#include "engine/actor/motion/actor_walk_step.c"
#include "engine/party/party/party_walk_probe.c"

static void Reset(s32 cell_x, s32 cell_y, int walk_type, int noclip) {
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_AreaMapBundle, 0, sizeof(g_AreaMapBundle));
    memset((u8*)&g_ScratchPad, 0, sizeof(g_ScratchPad));
    g_AreaMapBundle.width = 20;
    g_AreaMapBundle.height = 16;
    g_Game.current = &g_Game.members[0];
    SELF_SET(&g_Game.members[0]);
    g_Game.members[0].pos.x.fixed = cell_x << 16;
    g_Game.members[0].pos.y.fixed = cell_y << 16;
    ((Actor*)&g_Game.members[0])->direction = 0;
    s_walk_type = walk_type;
    s_noclip_enabled = noclip;
    s_height_reads = 0;
    s_blocked_calls = 0;
}

int main(void) {
    const Bof3HookDescriptor* desc;

    /* 1. Descriptor matches HOOK_NO_CLIP = 270. */
    desc = Bof3Hook_FindByApi("debug.noclip");
    assert(desc != NULL && desc->id == HOOK_NO_CLIP && desc->id == 270u);
    assert(desc->range_min == 0 && desc->range_max == 1);

    /* 2. HOOK_NOCLIP_ALLOW_STEP bounds and party-leader gating. */
    Reset(5, 5, 0, 1);
    assert(HOOK_NOCLIP_ALLOW_STEP(1 << 16, 1 << 16) == 1);
    assert(HOOK_NOCLIP_ALLOW_STEP(18 << 16, 14 << 16) == 1);
    assert(HOOK_NOCLIP_ALLOW_STEP(0, 5 << 16) == 0);
    assert(HOOK_NOCLIP_ALLOW_STEP(5 << 16, 0) == 0);
    assert(HOOK_NOCLIP_ALLOW_STEP(19 << 16, 5 << 16) == 0);
    assert(HOOK_NOCLIP_ALLOW_STEP(5 << 16, 15 << 16) == 0);
    g_AreaMapBundle.width = 2;
    assert(HOOK_NOCLIP_ALLOW_STEP(1 << 16, 1 << 16) == 0);
    g_AreaMapBundle.width = 20;
    SELF_SET(&g_Game.members[1]);
    assert(HOOK_NOCLIP_ALLOW_STEP(5 << 16, 5 << 16) == 0);
    SELF_SET(&g_Game.members[0]);
    s_noclip_enabled = 0;
    assert(HOOK_NOCLIP_ALLOW_STEP(5 << 16, 5 << 16) == 0);

    /* 3. Actor_StepWalk bypasses blocked wall when no-clip ON and inside bounds. */
    Reset(5, 5, 0, 1);
    assert(Actor_StepWalk() == 0);
    assert(s_height_reads == 1 && s_blocked_calls == 0);

    /* 4. Actor_StepWalk preserves intentional transitions (2, 4, 5). */
    Reset(5, 5, 2, 1);
    assert(Actor_StepWalk() == 0);
    assert(s_blocked_calls == 1);

    Reset(5, 5, 4, 1);
    assert(Actor_StepWalk() == 1);
    assert(s_blocked_calls == 1);

    Reset(5, 5, 5, 1);
    assert(Actor_StepWalk() == 1);
    assert(s_blocked_calls == 1);

    /* 5. Actor_StepWalk rejects OOB no-clip step. */
    Reset(0, 5, 0, 1);
    assert(Actor_StepWalk() == 1);
    assert(s_height_reads == 0 && s_blocked_calls == 1);

    /* 6. Party_CheckWalkStep bypasses blocked cells when no-clip ON and inside bounds. */
    Reset(5, 5, 0, 1);
    assert(Party_CheckWalkStep() == 0);
    Reset(5, 5, 0, 0);
    assert(Party_CheckWalkStep() == 1);
    Reset(0, 5, 0, 1);
    assert(Party_CheckWalkStep() == 1);

    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
@pytest.mark.parametrize(
    "extra_flags",
    [[], ["-fsanitize=undefined", "-fno-sanitize-recover=undefined"]],
)
def test_debug_noclip_hook(tmp_path: Path, extra_flags: list[str]) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    hook = tmp_path / "hook.h"
    hook.write_text(HOOK)
    harness = tmp_path / "harness.c"
    harness.write_text(PROBE)
    binary = tmp_path / "debug_noclip_hook"
    cmd = [
        "gcc",
        "-std=gnu90",
        "-O2",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-fwrapv",
        "-fno-strict-aliasing",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        *extra_flags,
        "-include",
        str(hook),
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        str(harness),
        str(ROOT / "native" / "hook_descriptors.c"),
        "-o",
        str(binary),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([binary], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr
