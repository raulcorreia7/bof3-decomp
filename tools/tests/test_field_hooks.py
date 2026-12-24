"""Run the field hook sites natively under a host that filters values and vetoes events."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

PRELUDE = """\
extern __UINTPTR_TYPE__ TestAddress(unsigned long);
#define PSX_ADDR(address) TestAddress(address)
int HostFilter(int id, int value);
int HostNotify(int id, int arg, int arg2, ...);
#define HOOK_VALUE(id, value, ...) HostFilter(id, value)
#define HOOK_EVENT(id, ...) HostNotify(id, __VA_ARGS__, 0, 0)
"""

HARNESS = r"""
#include <assert.h>
#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

GameState g_Game;
GameAreaState g_GameArea;
SaveData g_SaveData;
Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
Actor* g_CurrentActor;
PadState g_PadStates[2];
u16 g_InputMasks[INPUT_SLOT_COUNT];
Thread g_SysThreads[SYS_THREAD_COUNT];
FloorDamages g_PartyFloorDamages = {{{8, 0, 0}}};

u8 g_TextVariables[16][0x20];
const Offset2 g_FacingStepOffsets[8];
u8* Item_GetRecord(s32 category, s32 item) { (void)category; (void)item; return g_TextVariables[0]; }
bool Item_Add(s32 category, u8 item, s32 amount, s32 unused) { (void)category; (void)item; (void)amount; (void)unused; return 1; }
bool Game_TryWorldMapExit(s32 cell) { (void)cell; return 0; }

static int veto, event_id, event_arg, event_arg2;
int HostNotify(int id, int arg, int arg2, ...) {
    event_id = id;
    event_arg = arg;
    event_arg2 = arg2;
    return veto;
}
int HostFilter(int id, int value) {
    if (id == HOOK_FLOOR_DAMAGE) return value * 2;
    if (id == HOOK_EQUIP_REGEN) return value + 4;
    return value;
}

/* The head of the private examine record the chest step reads. */
static struct {
    u8 pad[4];
    u8 index, id, category;
} zenny = {{0}, 7, 1, GAME_NONE};
static int gifts, lost, healed, changes;
void* Actor_FindExamineRecord(void) { return &zenny; }
s32 SYS_TestFlag(void* bits, s32 index) { (void)bits; (void)index; return 0; }
void SYS_SetFlag(void* bits, u32 index) { (void)bits; (void)index; gifts++; }
void Game_RewardZenny(s32 amount) { (void)amount; gifts++; }
void SND_SEPlay(u16 id) { (void)id; }
void UI_MessageRequest(s32 id) { (void)id; }
s8 Actor_FindInRange(s32 x, s32 y, s32 reach) { (void)x; (void)y; (void)reach; return 3; }
s32 Area_CellGetCode(s32 x, s32 y) { (void)x; (void)y; return 0xA0; }
s32 Char_CountEquipped(s32 character, s32 group, s32 item) { (void)character; (void)group; return item != ACCESSORY_BALANCE_RING; }
void Char_HPAdd(s32 amount, u8 character) { (void)character; healed += amount; }
u16 Char_HPLose(s32 amount, s32 character) { (void)character; lost += amount; return 0; }
s32 Char_APSpend(s32 amount, s32 character) { (void)amount; (void)character; return 0; }
void Actor_RequestRoute(u8 direction) { (void)direction; }
void Game_SetEntryFromWorldMapPoint(void) { g_GameEntryAreaId = 12; }
void Game_RequestAreaChange(u16 area, u32 x, u32 y, u8 facing) { (void)area; (void)x; (void)y; (void)facing; changes++; }

int main(void) {
    static Actor actor;
    static PartyMember member;

    SELF_SET(&actor);
    g_Game.current = &member;

    actor.direction = 1;
    assert(Area_FindInteractTarget() == 3);
    veto = 1;
    assert(Area_FindInteractTarget() == -1);
    assert(event_id == HOOK_INTERACT && event_arg == 3);

    g_GameRequest = GAME_REQUEST_IDLE;
    Actor_LeaderExamineChest();
    assert(gifts == 0 && actor.header.step == 2);
    assert(event_id == HOOK_CHEST_OPEN && event_arg == 7);
    veto = 0;
    g_GameRequest = GAME_REQUEST_IDLE;
    Actor_LeaderExamineChest();
    assert(gifts == 2);

    Party_FloorDamageApply(0);
    assert(lost == 2 * g_PartyFloorDamages.damages[0].hp_loss);
    Party_RegenHPByEquipment();
    assert(healed == 3 * 5);

    g_GameRequestFlags = AREA_LOAD_FLAG_WORLD_MAP;
    g_InputMasks[WORLD_INPUT_ENTER] = 1;
    g_PadStates[0].pressed = 1;
    g_GameArea.area_id = 9;
    assert(Game_WorldMapRequest() && changes == 1);
    assert(event_id == HOOK_WORLD_MAP_ENTER && event_arg == 12 && event_arg2 == 9);
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_field_hooks_filter_values_and_veto_events(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path)
    prelude = tmp_path / "prelude.h"
    prelude.write_text(PRELUDE)
    harness = tmp_path / "harness.c"
    harness.write_text(HARNESS)
    exe = tmp_path / "field-hooks"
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
        "-Wl,--allow-multiple-definition",
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        "-include",
        str(prelude),
        str(harness),
        "src/engine/area/encounter/area_encounter_check.c",
        "src/engine/actor/task/actor_turn_step.c",
        "src/engine/party/party/party_walk_start.c",
        "src/engine/state/mode/game_action_requests.c",
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([exe], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr
