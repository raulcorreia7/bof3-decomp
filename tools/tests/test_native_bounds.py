"""Consolidated native bounds tests for field, party, render, and viewport emitters."""

from __future__ import annotations

import re
import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT

_SCRATCH_PRELUDE = (
    "extern __UINTPTR_TYPE__ TestAddress(unsigned long);\n"
    "#define PSX_ADDR(address) TestAddress(address)\n"
)


def _build_and_run_bounds(
    tmp_path: Path,
    name: str,
    harness_text: str,
    sources: list[str],
    sdk: Path,
    *,
    compiler: str = "gcc",
    extra_flags: list[str] = (),
) -> subprocess.CompletedProcess[str]:
    prelude = tmp_path / "scratch.h"
    prelude.write_text(_SCRATCH_PRELUDE, encoding="utf-8")
    harness = tmp_path / f"{name}.c"
    harness.write_text(harness_text, encoding="utf-8")
    exe = tmp_path / name
    cmd = [
        compiler,
        "-std=gnu89",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        *extra_flags,
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        "-include",
        str(prelude),
        *sources,
        str(harness),
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    return subprocess.run(
        [str(exe)], capture_output=True, text=True, check=False, timeout=15
    )


_EXAMINE_HARNESS = """\
#include <assert.h>
#include <stddef.h>
#include "engine/area/map/area_move_route.c"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

static Actor actor;
static int depth;
void PushMatrix(void) { depth++; }
void PopMatrix(void) { depth--; }
MATRIX* RotMatrix(SVECTOR* v, MATRIX* m) { return m; }
MATRIX* TransMatrix(MATRIX* m, VECTOR* v) { return m; }
void SetRotMatrix(MATRIX* m) {}
void SetTransMatrix(MATRIX* m) {}
void RotTrans(SVECTOR* v, VECTOR* out, s32* flags) {
    assert(depth == 1);
    out->vx = v->vx; out->vy = v->vy; out->vz = v->vz;
}

static AreaLoad empty_area;
static AreaLoad valid_area;
static PartyMember current_member;
GameState g_Game;
GameAreaState g_GameArea;
SaveData g_SaveData;
Thread g_SysThreads[SYS_THREAD_COUNT];
Actor* g_CurrentActor = &actor;
Actor* g_ScriptActor;
PadState g_PadStates[2];
u16 g_InputMasks[INPUT_SLOT_COUNT];
u8 s_RouteStepScratch[32];
const Step2 g_FacingCellSteps[FACING_COUNT] = {{0, -1}, {1, -1}, {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}};
u8 g_TextVariables[16][0x20];
Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
u8 s_RouteSlotAlternates[12];
char g_GameRewardZennyFormat[] = "%d";
#undef g_AreaLoads
AreaLoad* const g_AreaLoads[AREA_COUNT] = {&empty_area, &valid_area};

static s32 last_message;
static int message_calls;

u32 Script_Request(u8 index) { (void)index; return 0; }
s32 Area_FindInteractTarget(void) { return -1; }
ScenarioState g_ScenarioState;
static ScenarioHandlers chapter;
ScenarioHandlers* g_ScenarioHandlers[SCENARIO_COUNT] = {&chapter};
static s8 on_cell(s32 x, s32 y) {
    SELF_SET(&g_Actors[1]);
    return x == 3 && y == 4 ? 0 : -1;
}
s8 Game_CallArea(s32 x, s32 y) {
    SELF_SET(&g_Actors[2]);
    return x == 5 && y == 6;
}
void Area_RunSetupRecords(u8* entry) {
    assert(g_CurrentActor != &actor);
    g_CurrentActor->callback_index = *entry;
    g_CurrentActor->message_id = 12;
}
void UI_MessageRequest(s32 id) { last_message = id; message_calls++; }
void UI_MessageStartArea(s32 id) { last_message = id; message_calls++; }
s32 SYS_TestFlag(void* bits, s32 idx) { (void)bits; (void)idx; return 0; }
void SYS_SetFlag(void* bits, u32 idx) { (void)bits; (void)idx; }
void SND_SEPlay(u16 id) { (void)id; }
s32 Party_AddZenny(s32 amount, s32 skip_earned) { (void)amount; (void)skip_earned; return 0; }
u8* Item_GetRecord(s32 cat, s32 id) { (void)cat; (void)id; return g_SaveData.chest_flags; }
bool Item_Add(s32 cat, u8 id, s32 amount, s32 unused) {
    (void)cat; (void)id; (void)amount; (void)unused; return 1;
}

void Area_PickEntryRequestType(void) {}
void Area_SelectEntryMusic(s16 x, s16 y, u16 area_id) { (void)x; (void)y; assert(area_id < AREA_COUNT); }

s32 Area_TestCellCodeAhead(u8 code) {
    if (code == 0x50) {
        actor.direction = 0;
        return 1;
    }
    return 0;
}

int main(void) {
    TileRun run;
    ScriptState message = {0};
    s32 offset[3] = {1, 2, 3};
    u8 point[] = {1, 0, 0xFF, 0xFF, 2, 0};
    u8 callback = 7;
    u8* lists[] = {&callback};

    /* The three passengers board at distinct offsets. Padding is not another point. */
    assert(Area_SafeRoutePointSelector(AREA_ID_LOOP_ELEVATOR, 1) == 1);
    assert(Area_SafeRoutePointSelector(AREA_ID_LOOP_ELEVATOR, 2) == 2);
    assert(Area_SafeRoutePointSelector(AREA_ID_LOOP_ELEVATOR, 3) == 0);
    assert(Area_SafeRoutePointSelector(AREA_ID_MYRIA_STATION_AFTER_SAMPLES, 3) == 3);
    assert(Area_SafeRoutePointSelector(AREA_ID_MYRIA_STATION_AFTER_SAMPLES, 4) == 0);
    assert(Area_SafeRoutePointSelector(AREA_ID_NO_TEXT_25, 6) == 6);
    assert(Area_SafeRoutePointSelector(AREA_ID_NO_TEXT_25, 7) == 0);
    assert(Area_SafeRoutePointSelector(AREA_ID_TITLE_INTRO, 255) == 0);

    SELF_SET(&actor);
    assert(Game_ScenarioCall(3, 4) == 0);
    chapter.call = on_cell;
    assert(Game_ScenarioCall(3, 4) == 1 && SELF(Actor) == &actor);
    assert(Game_ScenarioCall(5, 6) == 1 && SELF(Actor) == &actor);
    g_ScenarioState.scenario_id = 1;
    assert(Game_ScenarioCall(5, 6) == 1 && SELF(Actor) == &actor);
    g_ScenarioState.scenario_id = -1;
    assert(Game_ScenarioCall(3, 4) == 0 && SELF(Actor) == &actor);
    g_ScenarioState.scenario_id = 0;
    g_Game.current = &current_member;
    g_Game.action_cooldown = 0;
    g_InputMasks[FIELD_INPUT_INTERACT] = 1;
    g_PadStates[0].pressed = 1;
    COORD_INT(actor.pos.x) = 10;
    COORD_FRAC(actor.pos.x) = 0;
    COORD_INT(actor.pos.y) = 10;
    COORD_FRAC(actor.pos.y) = 0;
    actor.voice_flags.scene_flag = 0;

    g_GameArea.request_flags = AREA_LOAD_FLAG_WORLD_MAP;
    s_RouteStepScratch[ROUTE_STEP_SCRATCH_COUNT - 1] = 1;
    Actor_RequestRoute(ROUTE_STEP_SCRATCH_COUNT / 2 - 1);
    assert(actor.mirror == 1);
    Actor_RequestRoute(ROUTE_STEP_SCRATCH_COUNT / 2);
    assert(actor.mirror == 1);
    g_GameArea.request_flags = 0;

    empty_area.tile_runs = NULL;
    empty_area.last_run = 0;
    g_GameArea.area_id = 0;
    actor.direction = 3;
    actor.header.mode = 2;
    actor.header.step = 5;
    assert(Actor_FindExamineRecord() == NULL);
    assert(Game_RequestInteract() == 0);
    assert(actor.direction == 3);
    assert(actor.header.mode == 2 && actor.header.step == 5);

    run.x = 10;
    run.y = 9;
    run.length = 1;
    run.flags = 2;
    valid_area.tile_runs = (u8*)&run;
    valid_area.last_run = 0;
    g_GameArea.area_id = 1;
    actor.direction = FACING_COUNT;
    assert(Actor_FindExamineRecord() == NULL);
    Area_GetRoutePointOffset(offset, 0);
    assert(offset[0] == 0 && offset[1] == 0 && offset[2] == 0);
    valid_area.route_points = point;
    Area_GetRoutePointOffset(offset, 255);
    assert(depth == 0 && offset[0] == 512 && offset[1] == -512 && offset[2] == -4);
    actor.direction = 3;
    actor.header.mode = 2;
    actor.header.step = 5;
    assert(Game_RequestInteract() == 0);
    assert(actor.direction == 3);
    assert(actor.header.mode == 2 && actor.header.step == 5);

    run.flags = 0;
    actor.direction = 3;
    actor.header.mode = 2;
    actor.header.step = 5;
    assert(Game_RequestInteract() == 1);
    assert(actor.direction == 0);
    assert(actor.header.mode == 7 && actor.header.step == 0);

    /* A scripted tile borrows the current actor only until it has resolved its callback. */
    run.key.raw = 0x8000;
    run.key.chest.item_type = 2;
    valid_area.setup_lists = lists;
    Actor_LeaderExamineStart();
    assert(g_Game.current->u.field.type == 7 && last_message == 12);
    assert(g_CurrentActor == &actor);
    valid_area.setup_lists = NULL;
    actor.header.step = 0;
    Actor_LeaderExamineStart();
    assert(last_message == MSG_SYSTEM_000 && actor.header.step == 1);

    message.message_id = 0x8000;
    assert(Actor_StartMessage(&message) == 0);
    g_GameArea.area_id = 2;
    assert(Actor_StartMessage(&message) == 0);
    assert(Actor_FindExamineRecord() == NULL);
    g_GameArea.area_id = AREA_COUNT;
    assert(Actor_FindExamineRecord() == NULL);
    Area_GetRoutePointOffset(offset, 1);
    assert(depth == 0 && offset[0] == 0 && offset[1] == 0 && offset[2] == 0);
    g_GameArea.area_id = 0;
    g_GameRequest = GAME_REQUEST_IDLE;
    actor.header.step = 0;
    message_calls = 0;
    Actor_LeaderExamineStart();
    assert(message_calls == 1 && last_message == MSG_SYSTEM_000);
    assert(g_GameRequest == GAME_REQUEST_MESSAGE && actor.header.step == 1);

    g_GameRequest = GAME_REQUEST_IDLE;
    actor.header.step = 0;
    message_calls = 0;
    Actor_LeaderExamineChest();
    assert(message_calls == 1 && last_message == 1);
    assert(g_GameRequest == GAME_REQUEST_MESSAGE && actor.header.step == 2);

    g_GameRequest = GAME_REQUEST_IDLE;
    Game_RequestAreaChange(0xFFFF, 0, 0, FACING_DOWN_RIGHT);
    assert(g_GameRequest == GAME_REQUEST_IDLE);
    Game_RequestAreaChange(1, 0, 0, FACING_DOWN_RIGHT);
    assert(g_GameRequest == GAME_REQUEST_AREA_CHANGE && g_GameEntryAreaId == 1);
    return 0;
}
"""

_BLACK_SHIP_HARNESS = """\
#include <assert.h>
#include "overlays/area/area135/14/area135_14.h"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
GameAreaState g_GameArea;
SaveData g_SaveData;
ActorTurnRamp g_ActorTurnRamps[ACTOR_TURN_RAMP_COUNT];
SpawnedActor g_SpawnedActors[ACTOR_SLOT_COUNT];
u8 g_ScriptVars[4];
u8 g_AreaDrawMode;
u16 g_ActorFacingAngles[8];
Actor* g_CurrentActor;
u8 g_AreaBlackShipMarkerSpawn[16] = {[0x0B] = 3};
static AreaDefRow marker_row = {{0, 0, 0, 0x20}};
static AreaLoad black_ship = {.def_rows = &marker_row};
#undef g_AreaLoads
AreaLoad* const g_AreaLoads[AREA_COUNT] = {&black_ship};

void Actor_ProjectVisible(void) {}
void Actor_ResetMotion(void) {}
void Actor_TurnRampClear(u8 index) { (void)index; }
s16 Area_HeightSample(s32 x, s32 y) { (void)x; (void)y; return 0; }
void Actor_SetOptionFlags(u8* flags) { (void)flags; }
void SYS_ClearFlag(void* bits, u32 bit_index) { (void)bits; (void)bit_index; }
u8 Actor_FindFreeSpawned(void) { return GAME_NONE; }

int main(void) {
    g_GameCellType = 6;
    g_GameLastCellType = 0;
    Area_BlackShipInit();
    assert(g_PartyActors[3].range_54.table == (s8*)&marker_row);
    Area_UpdateParty();
    assert(g_PartyActors[3].draw_layer == 6);
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_actor_find_examine_record_and_callers(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "examine-bounds",
        _EXAMINE_HARNESS,
        [
            "src/engine/actor/motion/actor_route_request.c",
            "src/engine/actor/motion/actor_wander.c",
            "src/engine/state/mode/game_action_requests.c",
            "src/engine/state/mode/game_scenario_call.c",
            "src/engine/actor/task/actor_turn_step.c",
            "src/engine/state/mode/game_area_change.c",
        ],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stdout + run.stderr


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_black_ship_marker_placed_before_draw(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "black-ship-bounds",
        _BLACK_SHIP_HARNESS,
        [
            "src/overlays/area/area135/14/area135_14.c",
            "src/engine/area/map/area_party_update.c",
            "src/engine/actor/task/actor_project_for_draw.c",
            "src/engine/actor/task/actor_spawn_record.c",
            "src/engine/sys/boot/sys_scratchpad.c",
        ],
        host_psyq_headers,
    )
    assert run.returncode == 0, run.stderr


_PARTY_HARNESS = r"""
#include <assert.h>
#include <string.h>
#include "engine/game/00/game_00.h"

GameState g_Game;
SaveData g_SaveData;
Actor* g_CurrentActor;
const u8 g_CharSlot[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static unsigned char s_scratchpad[1024];
__UINTPTR_TYPE__ TestAddress(unsigned long address) {
    return (__UINTPTR_TYPE__)(s_scratchpad + (address & 0x3FFUL));
}

static s32 s_clear_calls;
static u8 s_last_clear_slot;

void Char_ClearBattleAbilityCursors(void) {}
void Party_BattlersClearState(s32 slot) {
    s_clear_calls++;
    s_last_clear_slot = (u8)slot;
}
void Party_MemberLoadSprite(s32 id, s32 slot) {
    (void)id;
    (void)slot;
}

static void setup_three_member_party(void) {
    s32 i;
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_SaveData, 0, sizeof(g_SaveData));
    s_clear_calls = 0;
    s_last_clear_slot = 0xFF;

    g_PartySize = 3;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = CHAR_ID_RYU_ADULT;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][1] = CHAR_ID_NINA_ADULT;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][2] = CHAR_ID_GARR;

    g_SaveData.party.order[PARTY_ORDER_FIELD][0] = CHAR_ID_GARR;
    g_SaveData.party.order[PARTY_ORDER_FIELD][1] = CHAR_ID_RYU_ADULT;
    g_SaveData.party.order[PARTY_ORDER_FIELD][2] = CHAR_ID_NINA_ADULT;

    for (i = 0; i < 3; i++) {
        g_Game.members[i].header.flags = PARTY_MEMBER_FLAG_OCCUPIED;
        g_Game.members[i].chr.character_id = g_SaveData.party.order[PARTY_ORDER_FIELD][i];
        g_Game.members[i].character_index = g_CharSlot[g_Game.members[i].chr.character_id];
        g_Game.members[i].slot = (u8)i;
        g_Game.members[i].sheet_row = (u16)(i * 0x50);
        g_Game.members[i].clut_select = (u16)(i + 0x78);
        g_Game.members[i].script_record = 42;
    }
    g_SaveData.party.formation = 4;
}

int main(void) {
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_SaveData, 0, sizeof(g_SaveData));
    g_PartySize = 0;
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 0);
    assert(s_clear_calls == 0);

    setup_three_member_party();
    g_PartySize = 4;
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 4);
    assert(s_clear_calls == 0);

    g_PartySize = 255;
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 255);
    assert(s_clear_calls == 0);

    setup_three_member_party();
    Party_MemberRemove(CHAR_ID_MOMO);
    assert(g_PartySize == 3);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_GARR);
    assert(s_clear_calls == 0);

    setup_three_member_party();
    g_SaveData.party.order[PARTY_ORDER_FIELD][1] = CHAR_ID_MOMO;
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 3);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][1] == CHAR_ID_MOMO);
    assert(s_clear_calls == 0);

    Party_MemberRemove(CHAR_ID_MOMO);
    assert(g_PartySize == 3);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][1] == CHAR_ID_MOMO);
    assert(s_clear_calls == 0);

    setup_three_member_party();
    Party_MemberRemove(CHAR_ID_GARR);
    assert(g_PartySize == 2);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][1] == CHAR_ID_NINA_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][2] == GAME_NONE);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][1] == CHAR_ID_NINA_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][2] == GAME_NONE);
    assert(g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT);
    assert(g_Game.members[0].slot == 0);
    assert(g_Game.members[0].sheet_row == 0);
    assert(g_Game.members[0].clut_select == 0x78);
    assert(g_Game.members[0].script_record == GAME_NONE);
    assert(g_Game.members[0].character_index == g_CharSlot[CHAR_ID_RYU_ADULT]);
    assert(g_Game.members[1].chr.character_id == CHAR_ID_NINA_ADULT);
    assert(g_Game.members[1].slot == 1);
    assert(g_Game.members[1].sheet_row == 0x50);
    assert(g_Game.members[1].clut_select == 0x79);
    assert(g_Game.members[1].script_record == GAME_NONE);
    assert(g_Game.members[2].header.flags == 0);
    assert(s_clear_calls == 1 && s_last_clear_slot == 2);
    assert(g_SaveData.party.formation == 0);

    g_SaveData.party.formation = 2;
    Party_MemberRemove(CHAR_ID_NINA_ADULT);
    assert(g_PartySize == 1);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_ADULT);
    assert(g_Game.members[1].header.flags == 0);
    assert(s_clear_calls == 2 && s_last_clear_slot == 1);
    assert(g_SaveData.party.formation == 0);

    Party_MemberRemove(g_Game.members[2].chr.character_id);
    assert(g_PartySize == 1);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);

    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 0);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == GAME_NONE);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == GAME_NONE);
    assert(g_Game.members[0].header.flags == 0);
    assert(s_clear_calls == 3 && s_last_clear_slot == 0);

    setup_three_member_party();
    g_SaveData.party.formation = 2;
    Party_MemberRemove(CHAR_ID_NINA_ADULT);
    assert(g_PartySize == 2);
    assert(g_SaveData.party.formation == 2);
    return 0;
}
"""

_GATHER_HARNESS = r"""
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "engine/game/00/game_00.h"

GameState g_Game;
SaveData g_SaveData;
Actor* g_CurrentActor;
static unsigned char s_scratchpad[1024];
__UINTPTR_TYPE__ TestAddress(unsigned long address) {
    return (__UINTPTR_TYPE__)(s_scratchpad + (address & 0x3FFUL));
}

static s32 s_battler_clear_calls;
static s32 s_palette_clear_calls;
static s32 s_last_pal_x;
static s32 s_last_pal_y;

void Party_BattlersClearState(s32 slot) {
    (void)slot;
    s_battler_clear_calls++;
}
u8 Area_CellClearPalette(s32 x, s32 y) {
    s_palette_clear_calls++;
    s_last_pal_x = x;
    s_last_pal_y = y;
    return 0;
}

static void reset_gather(s32 party_size) {
    s32 i;
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_SaveData, 0, sizeof(g_SaveData));
    s_battler_clear_calls = 0;
    s_palette_clear_calls = 0;
    s_last_pal_x = -1;
    s_last_pal_y = -1;

    g_Game.party_size = party_size;
    g_PartyGatherActive = 1;
    g_PartyGatherMemberIndex = 0;
    g_PartyGatherOriginX = 0;
    g_PartyGatherOriginCellX = 7;
    g_PartyGatherOriginY = 0;
    g_PartyGatherOriginCellY = 9;
    g_Game.walk_flags = AREA_WALK_ACCEPT_LOCK | BIT(1) | BIT(2);
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        g_Game.members[i].header.flags = 0xFF;
        g_Game.members[i].status.field.flags.unsigned_value = 0xFF;
        g_Game.members[i].sub.sub_step = 5;
        g_Game.members[i].pick.vars = 99;
    }
}

int main(void) {
    reset_gather(1);
    Game_GatherStepFollow();
    assert((g_Game.members[0].header.flags & 0x40) == 0);
    assert((g_Game.members[0].status.field.flags.unsigned_value & 0x02) == 0);
    assert(s_battler_clear_calls == 1);
    assert(g_PartyGatherMemberIndex == 1);
    assert(s_palette_clear_calls == 1 && s_last_pal_x == 7 && s_last_pal_y == 9);
    assert(g_PartyGatherActive == 0);
    assert((g_Game.walk_flags & AREA_WALK_ACCEPT_LOCK) == 0);

    reset_gather(2);
    Game_GatherStepFollow();
    assert(g_PartyGatherMemberIndex == 1);
    assert(s_palette_clear_calls == 0);
    assert(g_PartyGatherActive == 1);

    g_Game.members[0].pos.x.fixed = 0x20000;
    Game_GatherStepFollow();
    assert((g_Game.members[1].header.flags & 0x40) == 0);
    assert(g_Game.members[1].header.mode == 2 && g_Game.members[1].header.step == 2);
    assert(g_Game.members[1].sub.sub_step == 0 && g_Game.members[1].pick.vars == 0);
    assert((g_Game.walk_flags & BIT(1)) == 0);
    assert((g_Game.walk_flags & BIT(2)) != 0);
    assert(g_PartyGatherMemberIndex == 2);
    assert(s_palette_clear_calls == 1);
    assert(g_PartyGatherActive == 0);
    assert((g_Game.walk_flags & AREA_WALK_ACCEPT_LOCK) == 0);

    reset_gather(3);
    g_GameFlags = BIT(1);
    Game_GatherStepFollow();
    assert(g_PartyGatherMemberIndex == 1 && s_palette_clear_calls == 0);

    g_Game.members[0].pos.y.fixed = 0x20000;
    Game_GatherStepFollow();
    assert((g_Game.members[1].header.flags & 0x40) != 0);
    assert((g_Game.walk_flags & BIT(1)) != 0);
    assert((g_Game.members[2].header.flags & 0x40) == 0);
    assert(g_Game.members[2].header.mode == 2 && g_Game.members[2].header.step == 2);
    assert((g_Game.walk_flags & BIT(2)) == 0);
    assert(g_PartyGatherMemberIndex == 3);
    assert(s_palette_clear_calls == 1);
    assert(g_PartyGatherActive == 0);

    reset_gather(4);
    g_PartyGatherMemberIndex = 1;
    g_Game.members[0].pos.x.fixed = 0x20000;
    Game_GatherStepFollow();
    assert((g_Game.members[1].header.flags & 0x40) == 0);
    assert((g_Game.members[2].header.flags & 0x40) == 0);
    assert(g_PartyGatherMemberIndex == 3);
    assert(s_palette_clear_calls == 0);

    reset_gather(3);
    g_PartyGatherMemberIndex = 16;
    g_Game.members[0].pos.x.fixed = 0x20000;
    Game_GatherStepFollow();
    assert(g_PartyGatherMemberIndex == 16);
    assert((g_Game.members[1].header.flags & 0x40) != 0);

    reset_gather(3);
    g_PartyGatherMemberIndex = 255;
    g_Game.members[0].pos.x.fixed = 0x20000;
    Game_GatherStepFollow();
    assert(g_PartyGatherMemberIndex == 255);
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
@pytest.mark.parametrize(
    "extra_flags",
    [[], ["-fsanitize=undefined", "-fno-sanitize-recover=bounds,shift"]],
)
def test_party_and_gather_bounds_o3(
    tmp_path: Path, host_psyq_headers: Path, extra_flags: list[str]
) -> None:
    o3_flags = [
        "-O3",
        "-fno-strict-aliasing",
        "-Werror=stringop-overflow",
        *extra_flags,
    ]
    run_party = _build_and_run_bounds(
        tmp_path,
        "party",
        _PARTY_HARNESS,
        ["src/engine/party/party/party_join.c"],
        host_psyq_headers,
        extra_flags=o3_flags,
    )
    assert run_party.returncode == 0, run_party.stdout + run_party.stderr
    run_gather = _build_and_run_bounds(
        tmp_path,
        "gather",
        _GATHER_HARNESS,
        ["src/engine/state/battle/game_battle_start.c"],
        host_psyq_headers,
        extra_flags=o3_flags,
    )
    assert run_gather.returncode == 0, run_gather.stdout + run_gather.stderr


_RENDER_HARNESS = """\
#include <assert.h>
#include "engine/game/00/game_00.h"
#include "engine/gfx/palette/palette.h"

static ScratchPad scratch;
static PaletteBank arena;
static PaletteBank colors;
uptr TestAddress(unsigned long address) {
    if (address == AREA_PALETTE_ARENA) return (uptr)arena;
    if (address == AREA_PALETTE_WORK) return (uptr)colors;
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

static Actor actor, other;
Actor* g_CurrentActor = &actor;
PaletteFade g_PaletteFades[PALETTE_FADE_COUNT];
GraphicsPaletteAnimation g_PaletteAnimations[PALETTE_ANIMATION_COUNT];
u8 g_PaletteCells[PALETTE_MAP_ROWS][PALETTE_MAP_COLUMNS];
u8 g_GfxPalettePending;
u8 s_PaletteFadeDivisors[PALETTE_FADE_TYPE_COUNT] = {16, 1};
u8 s_PaletteFadeCounts[PALETTE_FADE_TYPE_COUNT] = {1, 16};
u8 s_PaletteFadeScales[PALETTE_FADE_TYPE_COUNT] = {16};
u8 s_PaletteFadeRowDivisors[PALETTE_FADE_TYPE_COUNT] = {16, 1};
u8 s_PaletteFadeColorCounts[PALETTE_FADE_TYPE_COUNT] = {1, 16};
u8 s_PaletteFadeStrides[PALETTE_FADE_STRIDE_COUNT] = {16};
u8 s_PaletteSlotDivisors[PALETTE_FADE_TYPE_COUNT] = {16, 1};
u8 s_PaletteSlotStrides[PALETTE_FADE_TYPE_COUNT] = {16};
static int calls;
static void Start(void) { calls += 1; }
static void Update(void) { calls += 2; }
PORT(const) Callback g_GameFadeWhiteStepHandlers[2] = {Start, Update};
PORT(const) Callback g_GameFadeBlackStepHandlers[2] = {Start, Update};

static void CheckFade(ActorModeCallback dispatch, u8 flag) {
    static const u8 invalid_steps[] = {2, 255};
    unsigned int i;

    SELF_SET(&actor);
    for (i = 0; i < ARRAY_COUNT(invalid_steps); ++i) {
        actor.header.mode = ACTOR_MODE_FADE_WHITE;
        actor.vars[0] = ACTOR_MODE_WANDER;
        actor.interaction_flags = flag | ACTOR_INTERACTION_PENDING;
        actor.fade_slot = 0;
        g_PaletteFades[0].target = PALETTE_OWNER(i == 0 ? &actor : &other);
        g_PaletteFades[0].flags = PALETTE_FADE_ACTIVE;

        calls = 0;
        actor.vars[1] = 0;
        dispatch(&actor);
        actor.vars[1] = 1;
        dispatch(&actor);
        assert(calls == 3);

        actor.vars[1] = invalid_steps[i];
        dispatch(&actor);
        assert(calls == 3);
        assert(actor.header.mode == ACTOR_MODE_WANDER && actor.vars[1] == 0);
        assert(actor.interaction_flags == ACTOR_INTERACTION_PENDING);
        assert(g_PaletteFades[0].flags == (i == 0 ? 0 : PALETTE_FADE_ACTIVE));
    }
}

UvRect g_MenuClutStripCells[43] = {{0, 0, 32, 240}};
u8 g_MenuClutStripEntries[0x4C];
u8 g_MenuClutStripPalettes[4] = {0, 1, 2, 3};
static union { DR_MODE mode; SPRT sprite; } packet;
u8* g_GfxPrimCursor = (u8*)&packet;
u16 g_UITextCursorX, g_UITextCursorY, g_UITextLineStartX;
u8 g_TextVariables[TEXT_VARIABLE_SLOTS][TEXT_VARIABLE_LENGTH];
const u8 g_NumberRowShades[TEXT_NUMBER_SHADE_BYTES] = {0};
const u8 g_TextRowShades[TEXT_SMALL_SHADE_BYTES] = {0};
s32 GetGraphType(void) { return 0; }
static int modes, sprites;
static u16 last_clut;

u16 GetTPage(int tp, int abr, int x, int y) { return 0; }
u16 GetClut(int x, int y) { return x; }
void SetDrawMode(DR_MODE* p, int dfe, int dtd, int tpage, RECT* tw) {}
void SetSprt(SPRT* p) {}
void SetSemiTrans(void* p, int abe) {}
void GFX_AddPrim(u32 layer, u32 size) {
    assert(layer == GFX_LAYER_UI);
    if (size == sizeof(DR_MODE)) {
        ++modes;
    } else {
        assert(size == sizeof(SPRT));
        ++sprites;
        last_clut = packet.sprite.clut;
    }
}

int main(void) {
    u8 label[] = {'A', 'B'};
    PaletteAnimationStep frame = {1, 2, 1, 2};
    PaletteAnimationStep* frames[] = {&frame, NULL};
    SELF_SET(&actor);
    assert(GFX_PaletteAllocFade(&actor, 0, 0, 0, 0) == GAME_NONE);
    assert(!g_PaletteFades[0].flags);
    g_PaletteCells[0][0] = GAME_NONE;
    assert(GFX_PaletteAllocFade(&actor, 0, 0, 0, 0) == 0);
    GFX_PaletteFreeFade(0);
    assert(g_PaletteCells[0][0] == GAME_NONE);
    g_PaletteFades[0].flags = g_PaletteFades[1].flags = PALETTE_FADE_ACTIVE;
    g_PaletteFades[1].target = PALETTE_OWNER(&actor);
    g_PaletteFades[0].table_index = 7;
    g_PaletteFades[1].table_index = 255;
    Actor_PaletteFadesApply();
    assert(!g_GfxPalettePending);
    g_PaletteFades[1].table_index = 1;
    g_PaletteFades[1].saved_byte = 2;
    g_PaletteFades[1].cell_index = 28;
    colors[2][255] = 0x8421;
    colors[28][0] = 0xffff;
    Actor_PaletteFadesApply();
    assert(g_GfxPalettePending);
    assert(colors[28][0] == 0 && colors[28][255] == colors[2][255]);
    arena[27][255] = 0x1234;
    arena[28][255] = 0x4567;
    GFX_PaletteCopy(28);
    assert(colors[28][255] == 0x4567 && !colors[27][255]);
    GFX_PaletteReset();
    assert(colors[27][255] == 0x1234 && !colors[28][255] && !arena[28][255]);
    g_GfxPalettePending = 0;
    actor.palette_8bit = 7;
    GFX_PaletteUploadRows();
    actor.palette_8bit = 255;
    GFX_PaletteUploadRows();
    assert(!g_GfxPalettePending);
    actor.script_record = GAME_NONE;
    assert(GFX_PaletteStartAnimation((u8*)&actor, (u8*)frames) == 0);
    GFX_PaletteStepAnimation(0);
    actor.script_record = 1;
    GFX_PaletteStepAnimation(0);
    assert(!g_GfxPalettePending);
    actor.palette_8bit = actor.script_record = 0;
    colors[0][2] = 123;
    GFX_PaletteStepAnimation(0);
    assert(colors[0][1] == 123 && g_GfxPalettePending);
    CheckFade(Game_FadeDispatchWhite, ACTOR_INTERACTION_FADE_WHITE);
    CheckFade(Game_FadeDispatchBlack, ACTOR_INTERACTION_FADE_BLACK);
    Menu_DrawClutStrip(0);
    assert(modes == 1 && sprites == 10 && last_clut == 48);
    Menu_DrawClutStrip(3);
    assert(modes == 2 && sprites == 20 && last_clut == 96);
    Menu_DrawClutStrip(4);
    Menu_DrawClutStrip(255);
    assert(modes == 4 && sprites == 20);
    assert(UI_TextDrawGlyphs(0, 0, label) == label);
    assert(UI_TextDrawString(0, 0, 0, 0, label) == label);
    assert(sprites == 20);
    assert(UI_TextDrawGlyphs(0, 2, label) == label + 2);
    assert(UI_TextDrawString(0, 0, 0, 2, label) == label + 2);
    assert(sprites == 24);
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_map_command_boundaries(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "map-commands",
        r"""
#include <assert.h>
#include "engine/area/map/area_cell_tiles.c"

static u32 bundle[20];
AreaMap g_AreaMap;
u16 g_AreaCellGrid[AREA_CELL_GRID_ROWS][AREA_CELL_GRID_COLS];
Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
static int calls;
u8 g_AreaDrawFlags = AREA_DRAW_CELL_LAYERS;
u8 g_GfxPalettePending;
u32 g_FrameCount;
AreaCellPacketList g_AreaCellPacketLists[AREA_CELL_GRID_ROWS][AREA_CELL_PACKET_BANK_COUNT];

uptr TestAddress(unsigned long address) {
    assert(address == MAP_BUNDLE_BASE);
    return (uptr)bundle;
}

static void command(void* record) {
    assert(record == bundle + 16);
    ++calls;
    assert(calls == 1);
}
const BundleOpcodeCallback g_BundleOpcodes[BUNDLE_OPCODE_COUNT] = {0, 0, 0, command};

int main(void) {
    u8 cmd[4] = {0, 0, 1, 0};
    assert(Area_CellCommandFits(cmd, cmd + 4));
    assert(!Area_CellCommandFits(cmd, cmd + 3));
    cmd[2] = 0;
    assert(!Area_CellCommandFits(cmd, cmd + 4));
    cmd[2] = 2;
    assert(!Area_CellCommandFits(cmd, cmd + 4));
    cmd[2] = 1;
    cmd[3] = AREA_CELL_DRAW_HANDLER_COUNT;
    assert(!Area_CellCommandFits(cmd, cmd + 4));
    assert(Area_PacketListAt(sizeof(g_AreaCellPacketLists) - sizeof(AreaCellPacketList))
           == &g_AreaCellPacketLists[AREA_CELL_GRID_ROWS - 1][AREA_CELL_PACKET_BANK_COUNT - 1]);
    g_AreaMapBundle.record_list_offset = 16;
    bundle[16] = 1;
    Area_BundleRunRecords();
    Area_PaletteCycle();
    bundle[16] = 0x7F010000;
    Area_BundleRunRecords();
    bundle[16] = 0x80010000;
    Area_PaletteCycle();
    bundle[16] = 0x80010001;
    Area_PaletteCycle();
    assert(calls == 0 && !g_GfxPalettePending);
    bundle[16] = 0x00010000;
    Area_BundleRunRecords();
    assert(calls == 1);
    g_AreaMapBundle.cell_record_offset = 16;
    bundle[17] = 0x00010200;
    Area_CellIndex();
    assert(g_AreaCellGrid[1][1] == 1 && g_AreaCellGrid[3][2] == 2);
    assert(ACTOR_TURN_SLOT(&g_Actors[0]) == ACTOR_TURN_RAMP_COUNT - 1);
    assert(ACTOR_TURN_SLOT(&g_PartyActors[2]) == 2);
    assert(ACTOR_POOL_SLOT(&g_PartyActors[2]) == ACTOR_COUNT + 2);
    assert(ACTOR_POOL_SLOT(g_Actors + ARRAY_COUNT(g_Actors)) == -1);
    assert(sizeof(SPU_KEYCH(23)) == sizeof(u32));
    return 0;
}
""",
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=address,undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


def test_logo_stream_recovers_after_failed_read(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "logo-retry",
        r"""
#include <assert.h>
#include "logo/logo_start_stream.c"

s32 g_LogoRingBuffer = 1, g_LogoVlcBufferA = 2, g_LogoVlcBufferB = 3;
s32 g_LogoVlcBufferIndex, g_LogoCurrentFrame, g_LogoNextFrame;
volatile s32 g_LogoSlicePending;
s8 g_LogoCDFilterFile, g_LogoCDFilterChannel, g_LogoStreamLoc;
static u32 ram[4], frame[] = {0, 0, 17};
static int attempts, failed, missing;

uptr TestAddress(unsigned long address) {
    assert(address > 0 && address < 4);
    return (uptr)&ram[address];
}
void Logo_DecodeSlice(void) {}
void DecDCTReset(int mode) {}
int DecDCToutCallback(void (*callback)()) { return 0; }
void StSetRing(u32* base, u32 size) { assert(base == &ram[1]); }
void StSetStream(u32 mode, u32 start, u32 end, void (*a)(), void (*b)()) {}
CdlLOC* CdIntToPos(int lba, CdlLOC* loc) {
    loc->sector = lba;
    return loc;
}
int CdControl(u8 command, u8* param, u8* result) {
    if (command == CdlSetfilter) { assert(param[0] == 1 && param[1] == 1); }
    else assert(command == CdlSetloc && param[2] == 9);
    return 1;
}
int CdRead2(s32 mode) {
    attempts++;
    if (failed) return 0;
    assert(attempts <= 2);
    return attempts == 2;
}
u32 StGetNext(u32** data, u32** header) {
    if (missing) return 1;
    *data = &ram[1];
    *header = frame;
    return 0;
}
int DecDCTvlc(u32* data, u32* out) {
    assert(data == &ram[1] && out == &ram[2]);
    return 0;
}
u32 StFreeRing(u32* data) { return 0; }
int main(void) {
    assert(Logo_StartStream(9) == 0);
    assert(attempts == 2 && g_LogoNextFrame == 17);
    assert(LOGO_VLC_BUFFER(1) == &ram[3]);
    failed = 1;
    attempts = 0;
    assert(Logo_StartStream(9) == -1);
    assert(attempts == LOGO_CD_ATTEMPTS && g_LogoNextFrame == -1);
    attempts = failed = 0;
    missing = 1;
    assert(Logo_StartStream(9) == -1 && g_LogoNextFrame == -1);
    return 0;
}
""",
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=address,undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


def test_native_graphics_capacity(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "graphics-capacity",
        r"""
#include <assert.h>
#include "overlays/bmagic/magic008/00/magic008_00.h"

GFX_DEFINE_NATIVE_PRIM_ARENA();
u8 g_GfxBufferIndex = 1;
u8* g_GfxPrimCursor;
u8 g_GfxTransferCount;
PsxAddress g_GfxTransferSources[GFX_TRANSFER_QUEUE_COUNT];
u16 g_GfxTransferDestParams[GFX_TRANSFER_PARAM_COUNT];
static ScratchPad scratch;
static PartyMember caster;
static int upload;

uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

void Script_Select(u8 script) {
    assert(script == 12);
    if (upload && g_GfxTransferCount < GFX_TRANSFER_QUEUE_COUNT) {
        g_GfxTransferSources[g_GfxTransferCount++] = &caster.facing;
    }
}

int main(void) {
    u8 count;
    u8* limit = GFX_PRIM_BUFFER_LIMIT(1);
    size_t bytes = 16 * sizeof(POLY_F4) + 12 * sizeof(LINE_F4);
    int i;
    assert(PSX_GUEST_ADDR((uptr)0x80010000u) == 0x80010000u);
    if (sizeof(uptr) > 4) {
        assert(PSX_GUEST_ADDR((uptr)0x180010000ULL) == 0);
    }
    assert((uptr)GFX_PRIM_BUFFER_START(1) % sizeof(void*) == 0);
    assert(Gfx_PacketsFit(limit - bytes, limit, bytes));
    assert(!Gfx_PacketsFit(limit - bytes + 1, limit, bytes));
    g_GfxPrimCursor = limit - sizeof(RECT);
    for (i = 0; i < 128; i++) {
        GFX_STAGE_WINDOW(g_GfxPrimCursor + sizeof(RECT));
        GFX_CURSOR(POLY_GT4)->y3 = 42;
    }
    assert(g_GfxPrimCursor == limit);

    SELF_SET(&caster);
    MAGIC008_SELECT_HIT(count);
    assert(g_GfxTransferCount == 0);
    upload = 1;
    MAGIC008_SELECT_HIT(count);
    assert(g_GfxTransferCount == 0 && !g_GfxTransferSources[0]);
    g_GfxTransferCount = GFX_TRANSFER_QUEUE_COUNT;
    g_GfxTransferSources[GFX_TRANSFER_QUEUE_COUNT - 1] = &caster.facing;
    MAGIC008_SELECT_HIT(count);
    assert(g_GfxTransferCount == GFX_TRANSFER_QUEUE_COUNT);
    assert(g_GfxTransferSources[GFX_TRANSFER_QUEUE_COUNT - 1] == &caster.facing);
    return 0;
}
""",
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=address,undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


@pytest.mark.parametrize("compiler", ["gcc", "clang"])
def test_native_render_bounds(
    tmp_path: Path, host_psyq_headers: Path, compiler: str
) -> None:
    if not shutil.which(compiler):
        pytest.skip(f"no host {compiler}")
    run = _build_and_run_bounds(
        tmp_path,
        "render-bounds",
        _RENDER_HARNESS,
        [
            "src/engine/state/mode/game_fade.c",
            "src/engine/actor/task/actor_spawned.c",
            "src/engine/gfx/palette/gfx_palette_cells.c",
            "src/engine/gfx/palette/gfx_palette_fade.c",
            "src/engine/gfx/palette/gfx_palette_upload.c",
            "src/overlays/menu/start/08/menu_equip_windows.c",
            "src/engine/ui/text/ui_text_draw.c",
        ],
        host_psyq_headers,
        compiler=compiler,
        extra_flags=[
            "-fsanitize=address,undefined,bounds",
            "-fno-sanitize-recover=all",
        ],
    )
    assert run.returncode == 0, run.stdout + run.stderr

    run = _build_and_run_bounds(
        tmp_path,
        "restore-form-ubsan",
        _RESTORE_FORM_UBSAN,
        ["src/overlays/battle/battle/03/battle_flow.c"],
        host_psyq_headers,
        compiler=compiler,
        extra_flags=[
            "-no-pie",
            "-fsanitize=address,undefined",
            "-fno-sanitize-recover=all",
            "-Wl,--unresolved-symbols=ignore-in-object-files",
        ],
    )
    assert run.returncode == 0, run.stdout + run.stderr


_VP_PREFIX = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int left, right=320, sx, sy=120, packets;
static unsigned char scratch[2048];
#include <stdint.h>
static uintptr_t TestAddress(unsigned long address);
#define PSX_ADDR(addr) TestAddress(addr)
#define HOOK_VIEWPORT_LEFT() (left)
#define HOOK_VIEWPORT_RIGHT() (right)
#include "engine/slus/slus.h"
#include "hooks/viewport.h"
#include <inline_c.h>
static u32 bundle[16], bank[sizeof(PaletteBank) / sizeof(u32)];
static uintptr_t TestAddress(unsigned long address) {
    if (address - SCRATCH_PAD < sizeof(scratch)) return (uptr)scratch + (address - SCRATCH_PAD);
    if (address - AREA_PALETTE_WORK < sizeof(bank)) return (uptr)bank + (address - AREA_PALETTE_WORK);
    assert(address - MAP_BUNDLE_BASE < sizeof(bundle));
    return (uptr)bundle + (address - MAP_BUNDLE_BASE);
}
#undef gte_stsxy
#undef gte_stsxy2
#undef gte_stsxy3
static void projected(void *out) {s16 xy[2];xy[0]=sx;xy[1]=sy;memcpy(out,xy,sizeof(xy));}
#define gte_stsxy(p) projected(p)
#define gte_stsxy2(p) projected(p)
#define gte_stsxy3(a,b,c) (projected(a),projected(b),projected(c))
u8 *g_GfxPrimCursor;
u8 g_AreaDrawMode;
u32 g_FrameCount;
const u16 g_SpriteCellHeights[10]={0};
const s16 g_SpriteCellCornerX[54]={0};
const s16 g_SpriteCellCornerY[54]={0};
const u8 g_SpriteCellPartCounts[12]={1};
const u8 g_SpriteCellTopV[20]={0},g_SpriteCellBottomV[20]={0};
const u8 g_SpriteCellLeftU[12]={0},g_SpriteCellRightU[12]={0},g_SpriteCellCluts[12]={0};
void SetPolyFT4(POLY_FT4*p){p->code=0x2c;}
void SetPolyF4(POLY_F4*p){p->code=0x28;}
void SetPolyG4(POLY_G4*p){p->code=0x38;}
void SetDrawMode(DR_MODE*p,int dfe,int dtd,int tpage,RECT*tw){(void)p;(void)dfe;(void)dtd;(void)tpage;(void)tw;}
void SetSemiTrans(void*p,int abe){(void)p;(void)abe;}
void SetShadeTex(void*p,int tge){(void)p;(void)tge;}
void PushMatrix(void){}
void PopMatrix(void){}
AreaCamera g_AreaCamera;
MATRIX* RotMatrix(SVECTOR*r,MATRIX*m){(void)r;return m;}
MATRIX* MulMatrix2(MATRIX*a,MATRIX*b){(void)a;return b;}
void SetRotMatrix(MATRIX*m){(void)m;}
void SetTransMatrix(MATRIX*m){(void)m;}
void RotTrans(SVECTOR*v,VECTOR*o,s32*f){(void)v;o->vx=o->vy=o->vz=0;*f=0;}
int GetGraphType(void){return 0;}
s8 Area_TestCondition(s32 request){(void)request;return 1;}
void Area_ApplyTileToQuad(u32 word,POLY_FT4 *prim,s32 mode){(void)word;(void)prim;(void)mode;}
void GFX_AddPrim(u32 order,u32 bytes){(void)order;g_GfxPrimCursor+=bytes;++packets;}
s16 Area_HeightSample(s32 x,s32 y){(void)x;(void)y;return 0;}
s32 RotTransPers(SVECTOR *v,s32 *xy,s32 *depth,s32 *flag){(void)v;projected(xy);*depth=0;*flag=0;return 1125;}
s32 RotTransPers3(SVECTOR*a,SVECTOR*b,SVECTOR*c,s32*x,s32*y,s32*z,s32*p,s32*f){(void)a;(void)b;(void)c;projected(x);projected(y);projected(z);*p=0;*f=0;return 1125;}
s32 RotTransPers4(SVECTOR*a,SVECTOR*b,SVECTOR*c,SVECTOR*d,s32*x,s32*y,s32*z,s32*w,s32*p,s32*f){(void)d;projected(w);return RotTransPers3(a,b,c,x,y,z,p,f);}
"""

_VP_SUFFIX = r"""
AreaCameraMotion g_AreaCameraMotion;
AreaMap g_AreaMap;
POLY_FT4 g_AreaCellPrims[DECOMP_CELL_STORAGE][GFX_BUFFER_COUNT];
u8 g_GfxBufferIndex;
s32 Area_CellGetId(s32 x, s32 y) { return 0; }
u8 g_GfxPalettePending;
void SetDrawMove(DR_MOVE* p, RECT* r, int x, int y) {}
static void check_records(void) {
    POLY_FT4 buffer[8];
    ScenePart parts[10] = {0};
    u8 sprite[32] = {0};
    u32 palette[] = {3 << 16, 0, 0};
    u32 moves[] = {3 << 16, 0, 0, 0};
    AreaPatchWord patch[4] = {0};
    g_AreaMapBundle.width = g_AreaMapBundle.height = 1;
    patch[0].header.count = 3;
    patch[1].head.type = AREA_PART_PATCH_CELL;
    patch[1].head.column = 1;
    patch[3].word = 123;
    Area_ApplyCellPatches((u8*)patch);
    patch[1].head.column = 0;
    patch[0].header.count = 2;
    Area_ApplyCellPatches((u8*)patch);
    assert(!g_AreaCameraRefreshCount);
    patch[0].header.count = 3;
    Area_ApplyCellPatches((u8*)patch);
    assert(g_AreaCameraRefreshCount == 2 && bundle[AREA_MAP_BUNDLE_SIZE / 4] == 123);
    g_GfxPrimCursor = (u8*)buffer;
    sprite[9] = 1;
    sprite[11] = 1;
    Area_SceneDrawSprite(sprite, 128, 128);
    sprite[8] = 1;
    Area_SceneDrawSprite(sprite, 128, 128);
    Area_AnimateClut((u8*)palette);
    palette[0] |= 1;
    Area_AnimateClut((u8*)palette);
    palette[2] = (1u << 24) | (AREA_PALETTE_ROWS << 16);
    Area_AnimateClut((u8*)palette);
    palette[2] = (1u << 24) | (AREA_PALETTE_ROWS << 4);
    Area_AnimateClut((u8*)palette);
    Area_QueueMoveRect(moves);
    assert(!g_GfxPalettePending && packets == 0);

    bank[8] = 123;
    palette[2] = (1u << 24) | (1u << 12);
    Area_AnimateClut((u8*)palette);
    assert(g_GfxPalettePending && bank[0] == 123);

    /* Three thresholds span two words. The last frame must fit in the part list. */
    g_FrameCount = 2;
    parts[0].head.count = 10;
    parts[5].pick.extra = 3;
    parts[5].pick.limit[0] = 1;
    parts[5].pick.limit[1] = 2;
    parts[6].raw = 2;
    Area_DrawPartAnimation(parts, 128, 128);
    parts[5].pick.table = 3;
    Area_DrawPartAnimation(parts, 128, 128);
    parts[6].raw = 3;
    parts[0].head.count = 9;
    Area_DrawPartAnimation(parts, 128, 128);
    assert(packets == 0);
    parts[0].head.count = 10;
    Area_DrawPartAnimation(parts, 128, 128);
    assert(packets == 1);
    g_FrameCount = 0;

    /* Cell quad, Gouraud quad, and 3D part list bounds. */
    packets = 0;
    g_GfxPrimCursor = (u8*)buffer;
    g_GfxBufferIndex = GFX_BUFFER_COUNT;
    Area_CellDrawQuad(1, 0);
    g_GfxBufferIndex = 0;
    Area_CellDrawQuad(1, DECOMP_CELL_STORAGE);
    g_AreaCellPrims[1][1].pad2 = DECOMP_CELL_STORAGE;
    Area_CellDrawQuad(2, 1);
    g_AreaCellPrims[1][1].pad1 = DECOMP_CELL_STORAGE;
    Area_CellDrawQuad(4, 1);
    assert(packets == 0);
    g_AreaCellPrims[1][1].pad2 = 2;
    g_AreaCellPrims[1][1].pad1 = 3;
    Area_CellDrawQuad(7, 1);
    assert(packets == 3);

    packets = 0;
    g_GfxPrimCursor = (u8*)buffer;
    parts[0].head.count = 0;
    Area_DrawGouraudQuads(parts, 128, 128);
    parts[0].head.count = 5;
    Area_DrawGouraudQuads(parts, 128, 128);
    assert(packets == 2); /* Trailing layer draw mode only. */
    packets = 0;
    g_GfxPrimCursor = (u8*)buffer;
    parts[0].head.count = 9;
    Area_DrawGouraudQuads(parts, 128, 128);
    assert(packets == 3); /* Dithered draw mode + quad + trailing draw mode. */

    packets = 0;
    g_GfxPrimCursor = (u8*)buffer;
    parts[0].head.count = 2;
    Area_DrawParts(parts, 128, 128);
    parts[0].head.count = 5;
    Area_DrawParts(parts, 128, 128);
    assert(packets == 0);
    parts[0].head.count = 9;
    Area_DrawParts(parts, 128, 128);
    assert(packets == 1);
}
static int draw(int kind,int x,int y){
 POLY_FT4 buffer[8];ScenePart parts[6];u8 object[4]={0};u8 sprite[32]={0};
 memset((u8*)buffer,0,sizeof(buffer));memset((u8*)parts,0,sizeof(parts));parts[0].head.count=6;
 g_GfxPrimCursor=(u8*)buffer;packets=0;sx=x;sy=y;object[3]=1;
 sprite[8]=1;sprite[9]=1;sprite[10]=1;sprite[13]=16;sprite[15]=16;
 if(kind==0)Area_DrawPartQuads(parts,128,128);
 else if(kind==1)Area_DrawQuad(parts,128,128);
 else if(kind==2)Area_DrawCellSpritePairs(object,129,128);
 else Area_SceneDrawSprite(sprite,128,128);
 assert(g_GfxPrimCursor == (u8*)buffer + packets * sizeof(POLY_FT4));
 if(packets) assert(buffer[0].code == 0x2c);
 return packets;
}
int main(void){
 int kind,pad,native_pad,ws_pad,x,expected,margin;int pads[4]={99,59,80,60};
 int capacity=PSX_ABI?1024:4096;
 check_records();
 left=-120;
 assert(!VIEWPORT_SCROLLED_PAST(0,-120));
 assert(VIEWPORT_SCROLLED_PAST(1,-64)==!DECOMP_FEATURE_WIDESCREEN);
 assert(VIEWPORT_SCROLLED_PAST(1,-120));
 left=0;
 assert(VIEWPORT_SCROLLED_PAST(1,-64));
 assert(VIEWPORT_CELL_CAPACITY==(DECOMP_FEATURE_WIDESCREEN?capacity:1024));
 assert(sizeof(g_AreaCellPrims)/sizeof(g_AreaCellPrims[0])==capacity);
 assert(sizeof(g_AreaCellPrimFreeSlots)/sizeof(g_AreaCellPrimFreeSlots[0])==capacity);
 for(kind=0;kind<4;kind++){
  pad=pads[kind];
  native_pad=(DECOMP_FEATURE_WIDESCREEN&&kind<3)?(pad>0x60?pad:0x60):pad;
  left=0;right=320;
  for(x=-32768;x<=32767;x++){
   expected=x>=-native_pad&&x<=320+native_pad;
   assert((draw(kind,x,120)!=0)==expected);
  }
  assert(draw(kind,0,-256)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,0,440)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,0,-257)==0);
  assert(draw(kind,0,441)==0);
  left=-120;right=440;margin=120;
  ws_pad=DECOMP_FEATURE_WIDESCREEN?((pad>0xA0?pad:0xA0)+margin/4):pad;
  assert(draw(kind,-pad-1,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,321+pad,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,left-ws_pad,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,right+ws_pad,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,left-ws_pad-1,120)==0);assert(draw(kind,right+ws_pad+1,120)==0);
  assert(draw(kind,0,500)==0);
  left=-40;right=361;margin=41;
  ws_pad=DECOMP_FEATURE_WIDESCREEN?((pad>0xA0?pad:0xA0)+margin/4):pad;
  assert(draw(kind,left-ws_pad,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,right+ws_pad,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,left-ws_pad-1,120)==0);assert(draw(kind,right+ws_pad+1,120)==0);
  printf("kind=%d retail_margin=%d margin_packet_count=%d\n",kind,pad,draw(kind,321+pad,120));
 }
 return 0;
}
"""

_QUAKE_HELPERS = r"""
#undef gte_ldv0
#undef gte_ldv3c
#undef gte_rtps
#undef gte_rtpt
#define gte_ldv0(p) ((void)(p))
#define gte_ldv3c(p) ((void)(p))
#define gte_rtps() ((void)0)
#define gte_rtpt() ((void)0)
static s32 BMagic_QuakeSampleWave(s32 x, s32 y){(void)x;(void)y;return 0;}
"""

_QUAKE_SUFFIX = r"""static int draw(int x,int y){
 POLY_FT4 buffer[8];ScenePart parts[6];
 memset((u8*)buffer,0,sizeof(buffer));memset((u8*)parts,0,sizeof(parts));parts[0].head.count=6;
 g_GfxPrimCursor=(u8*)buffer;packets=0;sx=x;sy=y;
 BMagic_QuakeDrawTile(parts,128,128);
 assert(g_GfxPrimCursor == (u8*)buffer + packets * sizeof(POLY_FT4));
 if(packets) assert(buffer[0].code == 0x2c);
 return packets;
}
int main(void){
 int x,expected,ws_pad;
 left=0;right=320;
 for(x=-32768;x<=32767;x++){
  expected=(u16)(x+0x63)<0x207U;
  assert((draw(x,120)!=0)==expected);
 }
 assert(draw(120,-256)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(120,440)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(120,-257)==0);
 assert(draw(120,441)==0);
 left=-53;right=373;
 ws_pad=DECOMP_FEATURE_WIDESCREEN?(0xA0+53/4):99;
 assert(draw(-120,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(450,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(-53-ws_pad,120)==DECOMP_FEATURE_WIDESCREEN);assert(draw(373+ws_pad,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(-53-ws_pad-1,120)==0);assert(draw(373+ws_pad+1,120)==0);
 left=-120;right=440;
 ws_pad=DECOMP_FEATURE_WIDESCREEN?(0xA0+120/4):99;
 assert(draw(-200,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(500,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(-120-ws_pad,120)==DECOMP_FEATURE_WIDESCREEN);assert(draw(440+ws_pad,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(-120-ws_pad-1,120)==0);assert(draw(440+ws_pad+1,120)==0);
 left=0;right=320;
 assert(draw(120,500)==0);
 return 0;
}
"""


def _extract_fn(source: str, name: str) -> str:
    signature = f"void {name}("
    qualifier = "MATCH static " if "MATCH static " + signature in source else "MATCH "
    start = source.index(qualifier + signature)
    return source[start : source.index("\n}", start) + 2]


def _run_vp_probe(
    tmp_path: Path, name: str, text: str, sdk: Path, widescreen: int
) -> None:
    source = tmp_path / f"{name}.c"
    source.write_text(text, encoding="utf-8")
    exe = tmp_path / name
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-O1",
            "-D_LANGUAGE_C",
            "-DLANGUAGE_C",
            "-DTARGET_PSX=0",
            f"-DDECOMP_FEATURE_WIDESCREEN={widescreen}",
            "-I",
            str(ROOT / "include"),
            "-I",
            str(ROOT / "src"),
            "-isystem",
            str(sdk),
            str(source),
            "-o",
            str(exe),
        ],
        check=True,
        capture_output=True,
        text=True,
    )
    subprocess.run([str(exe)], check=True, capture_output=True, text=True)


@pytest.mark.parametrize("widescreen", [0, 1])
@pytest.mark.skipif(not shutil.which("cc"), reason="requires a host C compiler")
def test_area_part_packets(
    tmp_path: Path, host_psyq_headers: Path, widescreen: int
) -> None:
    cells = (ROOT / "src/engine/area/map/area_cell_tiles.c").read_text()
    records = cells[
        cells.index("typedef struct AreaSceneSpriteRecord {") : cells.index(
            "/* Draws one sprite of a scene record"
        )
    ]
    records += (
        next(
            line
            for line in cells.splitlines()
            if line.startswith("#define MOVE_ENTRY_PAD_BYTES")
        )
        + "\n"
    )
    for name in ("AreaPatchWord", "AreaBundleRecordWord", "MoveEntry"):
        end = f"}} {name};"
        records += cells[
            cells.index(f"typedef union {name} {{") : cells.index(end) + len(end)
        ]
    functions = "\n".join(
        _extract_fn(cells, name)
        for name in (
            "Area_ApplyCellPatches",
            "Area_CellDrawQuad",
            "Area_DrawGouraudQuads",
            "Area_DrawParts",
            "Area_DrawPartQuads",
            "Area_DrawQuad",
            "Area_DrawCellSpritePairs",
            "Area_DrawPartAnimation",
            "Area_AnimateClut",
            "Area_QueueMoveRect",
            "Area_SceneDrawSprite",
        )
    )
    _run_vp_probe(
        tmp_path,
        "parts",
        _VP_PREFIX + records + functions + "\n" + _VP_SUFFIX,
        host_psyq_headers,
        widescreen,
    )


@pytest.mark.parametrize("widescreen", [0, 1])
@pytest.mark.skipif(not shutil.which("cc"), reason="requires a host C compiler")
def test_quake_tile_packets(
    tmp_path: Path, host_psyq_headers: Path, widescreen: int
) -> None:
    quake = (ROOT / "src/overlays/bmagic/magic102/03/quake.c").read_text()
    _run_vp_probe(
        tmp_path,
        "quake",
        _VP_PREFIX
        + _QUAKE_HELPERS
        + _extract_fn(quake, "BMagic_QuakeDrawTile")
        + _QUAKE_SUFFIX,
        host_psyq_headers,
        widescreen,
    )


_RAW_HORIZONTAL_CULL = re.compile(
    r"\bif\b.*(?:prim->x0|screen\[0\]|screen_x(?:\.signed_value)?|"
    r"SPAD_SCREEN_U16\[0\]|D_1F800034\[0\])\s*\+"
)
_RAW_HORIZONTAL_CULL_ALLOWED = {
    (
        "src/overlays/area/area102/13/area102_13.c",
        "if ((u16)(g_ScratchPad.screen[0] + 0x14) >= 0x169 || "
        "(u16)(g_ScratchPad.screen[1] + 0x14) >= 0x169) {",
    ),
}


@pytest.mark.skipif(not shutil.which("cc"), reason="requires a host C compiler")
def test_ws_cell_packet_capacity_and_reset(tmp_path: Path) -> None:
    src = tmp_path / "cell_packets.c"
    src.write_text(
        r"""
#include <assert.h>
#define DECOMP_FEATURE_WIDESCREEN 1
#define TARGET_PSX 0
#include "platform/config.h"
#include "hooks/viewport.h"
u32 g_AreaWsCellPackets[VIEWPORT_CELL_CAPACITY];
u16 g_AreaWsCellPacketCount;
int main(void) {
    u32 i, idx;
    assert(VIEWPORT_CELL_PACKET_CAPACITY == 4096U);
    VIEWPORT_RESET_CELL_PACKETS();
    assert(VIEWPORT_CELL_PACKET_COUNT == 0);
    for (i = 0; i < 600U; ++i) {
        VIEWPORT_EMIT_CELL_PACKET(idx, 0x10000000U + i);
        assert(idx == i);
    }
    assert(VIEWPORT_CELL_PACKET_COUNT == 600U);
    assert(VIEWPORT_CELL_PACKETS[0] == 0x10000000U);
    assert(VIEWPORT_CELL_PACKETS[256] == 0x10000100U);
    assert(VIEWPORT_CELL_PACKETS[599] == 0x10000257U);
    for (i = 600U; i < VIEWPORT_CELL_CAPACITY + 10U; ++i) {
        VIEWPORT_EMIT_CELL_PACKET(idx, 0x20000000U + i);
    }
    assert(VIEWPORT_CELL_PACKET_COUNT == VIEWPORT_CELL_PACKET_CAPACITY);
    assert(VIEWPORT_CELL_PACKETS[VIEWPORT_CELL_PACKET_CAPACITY - 1] ==
           0x20000000U + VIEWPORT_CELL_PACKET_CAPACITY - 1);
    VIEWPORT_RESET_CELL_PACKETS();
    assert(VIEWPORT_CELL_PACKET_COUNT == 0);
    return 0;
}
""",
        encoding="utf-8",
    )
    exe = tmp_path / "cell_packets"
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-Wall",
            "-Wextra",
            "-Werror",
            f"-I{ROOT / 'include'}",
            str(src),
            "-o",
            str(exe),
        ],
        check=True,
    )
    subprocess.run([str(exe)], check=True)


def test_no_fixed_horizontal_draw_culls() -> None:
    found = []
    for source in sorted((ROOT / "src").rglob("*.c")):
        relative = source.relative_to(ROOT).as_posix()
        if (
            "overlay_data" in source.name
            or source.name == "data.c"
            or "_data" in source.name
        ):
            continue
        for lineno, line in enumerate(source.read_text().splitlines(), 1):
            stripped = line.strip()
            if stripped.startswith(("/*", "*")):
                continue
            if (relative, stripped) in _RAW_HORIZONTAL_CULL_ALLOWED:
                continue
            if _RAW_HORIZONTAL_CULL.search(stripped):
                found.append(f"{relative}:{lineno}: {stripped}")
    assert not found, "fixed horizontal screen bounds bypass VIEWPORT_*:\n" + "\n".join(
        found
    )


_BATTLE_STAT_MULT_HARNESS = """\
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "battle/records.h"

GameState g_Game;
BattleState g_Battle;
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];

int main(void) {
    s8* p;
    memset(&g_Game, 0, sizeof(g_Game));
    memset(&g_Battle, 0, sizeof(g_Battle));
    memset(g_BattleEnemyBattlers, 0, sizeof(g_BattleEnemyBattlers));

    p = &BATTLE_TARGET_STAT_MULTIPLIER(0, 2);
    assert(p == (s8*)&g_Game.members[0].status.stat_multipliers[2]);
    *p = 3;
    assert(g_Game.members[0].status.stat_multipliers[2] == 3);

    p = &BATTLE_TARGET_STAT_MULTIPLIER(3, 1);
    assert(p == &g_BattleEnemyBattlers[0].stat_multipliers[1]);
    *p = -2;
    assert(g_BattleEnemyBattlers[0].stat_multipliers[1] == -2);

    p = &BATTLE_TARGET_STAT_MULTIPLIER(10, 3);
    assert(p == &g_BattleEnemyBattlers[7].stat_multipliers[3]);

    /* OOB target (>= BATTLE_TURN_SLOT_COUNT) and OOB stat index clamp safely without UB. */
    p = &BATTLE_TARGET_STAT_MULTIPLIER(11, 9);
    assert(p == &g_BattleEnemyBattlers[0].stat_multipliers[0]);
    p = &BATTLE_TARGET_STAT_MULTIPLIER(1, 9);
    assert(p == (s8*)&g_Game.members[1].status.stat_multipliers[0]);
    return 0;
}
"""


_SCENE_SETUP_PARTY_HARNESS = """\
#include <assert.h>
#include <stddef.h>
#include "engine/game/00/game_00.h"

static ScratchPad scratch;
static u8 palette_stage[0x200];
uptr TestAddress(unsigned long address) {
    if (address == SCRATCH_PAD) {
        return (uptr)&scratch;
    }
    return (uptr)palette_stage;
}

static AreaLoad test_area;
GameState g_Game;
GameAreaState g_GameArea;
SaveData g_SaveData;
Thread g_SysThreads[SYS_THREAD_COUNT];
Actor* g_CurrentActor;
#undef g_AreaLoads
AreaLoad* const g_AreaLoads[AREA_COUNT] = {&test_area};

u32 Script_Request(u8 index) { (void)index; return 0u; }
void Party_MemberSwap(u32 a, u32 b, u32 skip) { (void)a; (void)b; (void)skip; }
void Area_ScrollStartRoute(u8 route) { (void)route; }
void Party_BattlersClearState(s32 idx) { (void)idx; }
void GFX_PaletteLoad(u8* dest, s32 mode) { (void)dest; (void)mode; }

int main(void) {
    u8 script_def[3] = { 0x82, 10, 11 };
    u8 strict_def[8] = { 0x03, 1, 2, 3, 10, 11, 12, 0 };
    u8* scripts_table[2];
    uptr actor_indices[16];
    int k;
    for (k = 0; k < 16; k++) {
        actor_indices[k] = 0u;
    }
    scripts_table[0] = strict_def;
    scripts_table[1] = script_def;
    test_area.scripts_14 = scripts_table;
    test_area.actor_indices = actor_indices;

    g_GameArea.area_id = 0;
    g_Game.members[0].chr.character_id = 1;
    g_Game.members[1].chr.character_id = 2;
    g_Game.members[2].chr.character_id = 3;
    g_Game.party_size = 3;

    /* type == 0x80 with g_PartySize (3) > count (2) must clamp to count and not OOB read past script_def[3]. */
    assert(Scene_SetupParty(1) == 0);
    /* Normal type == 0 with mismatched size returns 1 cleanly. */
    g_Game.party_size = 2;
    assert(Scene_SetupParty(0) == 1);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires host gcc")
def test_battle_stat_mult_ptr_and_scene_setup_party_bounds(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    asan = ["-fsanitize=address,undefined", "-fno-omit-frame-pointer"]
    res1 = _build_and_run_bounds(
        tmp_path,
        "battle_stat_mult_ptr",
        _BATTLE_STAT_MULT_HARNESS,
        [],
        host_psyq_headers,
        extra_flags=asan,
    )
    assert res1.returncode == 0, res1.stderr

    res2 = _build_and_run_bounds(
        tmp_path,
        "scene_setup_party_bounds",
        _SCENE_SETUP_PARTY_HARNESS,
        ["src/engine/state/scene/scene_setup_party.c"],
        host_psyq_headers,
        extra_flags=asan,
    )
    assert res2.returncode == 0, res2.stderr


def test_battle_panel_groups(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "battle-panel-groups",
        r"""
#include <assert.h>
#include "overlays/battle/battle/15/battle_enemy_setup.c"

BattleState g_Battle;
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
MenuPanelTask g_UIPanelTasks[MENU_PANEL_COUNT];
static int panels;

u8 UI_PanelOpenTask(u8 index, u8 panel) {
    assert(index == 12 - panels && panel == 3);
    panels++;
    return 0;
}

int main(void) {
    int i, dir;
    g_Battle.enemy_count = BATTLE_ENEMY_SLOT_COUNT;
    for (dir = 0; dir < BATTLE_SCROLL_DIR_COUNT; ++dir) {
        g_Battle.scroll_dir = dir;
        panels = 0;
        for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; ++i) {
            g_BattleEnemyBattlers[i].header.flags = 1;
            g_BattleEnemyBattlers[i].enemy_id.byte.type = i;
        }
        Battle_PlaceEnemyPanels();
        assert(panels == BATTLE_ENEMY_SLOT_COUNT);
        panels = 0;
        for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; ++i) {
            g_BattleEnemyBattlers[i].header.flags = 0;
        }
        Battle_PlaceEnemyPanels();
        assert(!panels);
        g_BattleEnemyBattlers[1].header.flags = 1;
        g_BattleEnemyBattlers[1].enemy_id.byte.type = 0;
        Battle_PlaceEnemyPanels();
        assert(panels == 1 && g_UIPanelTasks[12].v.gauge.slot == 4);
    }
    return 0;
}
""",
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


def test_script_control_records(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "script-control-records",
        r"""
#include <assert.h>
#include "engine/actor/script/script_labels.c"
u8 s_ActorScriptLengths[BYTE_VALUE_COUNT];
#include "engine/area/map/area_setup_script.c"
#include "engine/area/map/area_skip_setup_branch.c"
#include "engine/area/map/area_run_setup_chain_body.c"
#include "engine/area/map/area_skip_setup_chain_body.c"
#include "engine/area/map/area_skip_setup_if_chain.c"

s16 g_ScriptScenarioId;
ScenarioState g_ScenarioState;
u8 s_ScriptOpcodeLengths[SETUP_SCRIPT_OPCODE_COUNT];
static u8 match(u8** cursor) { return **cursor == 1; }
const ScriptOpCallback g_AreaScriptTests[AREA_SCRIPT_TEST_COUNT] = {match};
u8* Area_RunSetupRecord(u8* script) { assert(0); return script; }

int main(void) {
    u8 bad[] = {0xF2, 0xFF};
    u8 invalid[] = {0xF0, 0x1F, 0, 0xFE, 0xFF};
    u8 chain[] = {0xF4, 0, 0xF6, 1, 0xFF};
    u8 skip[] = {0xF0, 0, 0, 0xF4, 0, 0xFF};
    u8 nested[] = {0xF0, 0, 1, 0xF1, 0, 0, 0xF9, 7, 0xFE, 0xFD, 0xF9, 8, 0xFE, 0xFF};
    ScriptState state = {0};
    u8 labels[] = {0x10, ACTOR_SCRIPT_FLOW_SKIP, 7};
    state.cursor = ACTOR_SCRIPT_LABEL_FLAG;
    assert(Script_FindLabel(&state, 7, labels) == 0);
    s_ActorScriptLengths[0x10] = 1;
    assert(Script_FindLabel(&state, 7, labels) == 1);
    Area_RunSetupRecords(bad);
    Area_RunSetupRecords(invalid);
    Area_RunSetupRecords(chain);
    Area_RunSetupRecords(skip);
    Area_RunSetupRecords(nested);
    assert(g_ScriptScenarioId == 7);
    return 0;
}
""",
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=address,undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


def test_fairy_casino_draws(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "fairy-casino-draws",
        r"""
#include <assert.h>
#include "overlays/commu/commu02/08/fairy_casino.c"

Commu02Scratch g_Commu02Scratch;
u8 g_Commu02Selection, g_Commu02Tick, g_CommuSubStep;
u8 g_WordPhraseFirst, g_WordPhraseSecond;
u8 g_WordPhraseLayouts[WORD_PHRASE_LAYOUT_COUNT][WORD_PHRASE_SLOT_COUNT] = {{0, 0, 0, 9}};
u8 g_WordPhraseRanges[WORD_PHRASE_CAT_COUNT][WORD_PHRASE_RANGE_FIELDS] = {{0, 22}};
u8 g_WordPhrasePatterns[WORD_PHRASE_PATTERN_COUNT][WORD_PHRASE_PATTERN_FIELDS] = {{0, 0, 255}};
u8 g_TextVariables[TEXT_VARIABLE_SLOTS][TEXT_VARIABLE_LENGTH];
u8 g_CasinoNumbersPrizes[CASINO_PRIZE_ENTRY_COUNT][CASINO_PRIZE_FIELD_COUNT];
SaveData g_SaveData;
u8* g_FairyActiveActor;
u8 g_UITextFormatBuffer[UI_TEXT_FORMAT_BUFFER_SIZE];
static u16 messages[700];
static int draws;
void UI_TextDraw(s16 x, s16 y, s32 palette, u32 count, u8* text) { draws++; }
static int calls;
int rand(void) { assert(++calls < 1000000); return 0; }
uptr TestAddress(unsigned long address) {
    assert(address >= PSX_ARENA_TEXT && address - PSX_ARENA_TEXT < sizeof(messages));
    return (uptr)messages + (address - PSX_ARENA_TEXT);
}

int main(void) {
    unsigned used = 0;
    int i;
    for (i = 256; i < 260; i++) messages[i] = 1000;
    Fairy_RollWordPhrase();
    for (i = 0; i < 3; i++) {
        assert(g_Commu02Scratch.words.picked[i] == i);
    }
    {
        u8 actor[6] = {0};
        g_FairyActiveActor = actor;
        g_WordPhraseFirst = 0;
        g_WordPhraseSecond = 255;
        memset((u8*)&messages[500], 'A', 300);
        Fairy_DrawWordPhrase();
        assert(!draws);
        messages[501] = 0;
        Fairy_DrawWordPhrase();
        assert(draws == 2);
    }
    FairyCasino_ShuffleCards();
    for (i = 0; i < 9; i++) {
        assert(g_Commu02Scratch.bytes[i] >= 1 && g_Commu02Scratch.bytes[i] <= 9);
        used |= 1u << g_Commu02Scratch.bytes[i];
    }
    assert(used == 0x3FE);
    g_CasinoNumbersPrizes[47][1] = 9;
    assert(CASINO_PRIZE_FIELD(94, 1) == 9);
    messages[496] = 1100;
    messages[560] = 1100;
    for (i = 550; i < 558; i++) messages[i] = 0x4141;
    Fairy_GenerateName();
    assert(g_Commu02Scratch.bytes[4] == 'A' && g_Commu02Scratch.bytes[5] == 0);
    return 0;
}
""",
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


def test_disc_and_dma_failures(tmp_path: Path, host_psyq_headers: Path) -> None:
    emi = (ROOT / "src/engine/emi/loader/emi.c").read_text()
    run = _build_and_run_bounds(
        tmp_path,
        "disc-and-dma-failures",
        r"""
#include <assert.h>
#include "engine/sys/boot/sys_load_exe.c"
#include "engine/cd/drive/cd_callbacks.c"

EMIStream g_EmiStream;
EMIBank g_EmiBanks[SND_BANK_COUNT];
u8 g_EmiVRAMType, g_EmiVRAMRow, g_EmiVRAMEntryCount, g_EmiVRAMStep;
s32 SpuSetTransferMode(s32 mode) { assert(0); return 0; }
void SsVabClose(s16 id) { assert(0); }
s16 SsVabOpenHeadSticky(u8* data, s16 id, u32 addr) { assert(0); return -1; }
"""
        + _extract_fn(emi, "EMI_LoadCompressed")
        + _extract_fn(emi, "EMI_LoadToVRAM")
        + _extract_fn(emi, "EMI_VABLoadBody")
        + r"""

AreaRuntimePointers g_AreaRuntime;
struct XF_HDR g_LogoHeader;
static u32 sector[EMI_SECTOR_SIZE / 4], payload[EMI_SECTOR_SIZE / 4];
static int mode, calls, frames, polls;

uptr TestAddress(unsigned long address) {
    assert(address == 0x801CE000);
    return (uptr)payload;
}
CdlFILE* CdSearchFile(CdlFILE* file, char* path) {
    file->size = 2 * EMI_SECTOR_SIZE;
    return file;
}
int CdControl(u8 command, u8* param, u8* result) { return 1; }
int CdControlB(u8 command, u8* param, u8* result) { return 1; }
int CdPosToInt(CdlLOC* pos) { return 1; }
CdlLOC* CdIntToPos(int lba, CdlLOC* pos) { return pos; }
int CdRead(int count, u32* dst, int speed) {
    calls++;
    assert(count == 1);
    if (mode == 0) return 0;
    if (dst == sector) {
        struct XF_HDR header = {0};
        memcpy(header.key, "PS-X EXE", 8);
        header.exec.pc0 = header.exec.t_addr = 0x801CE000;
        header.exec.t_size = mode == 2 ? 0xFFFFF800u : EMI_SECTOR_SIZE;
        memcpy(dst, &header, sizeof(header));
    } else {
        assert(dst == payload);
    }
    return 1;
}
int CdReadSync(int sync, u8* result) {
    assert(sync == 1);
    return mode == 1;
}
int VSync(int sync) { frames++; return 0; }
static s16 ready(s16 type) {
    ++polls;
    if (mode == 0) return 0;
    return mode == 1 ? -1 : polls == 3;
}
int main(void) {
    u8 result[8] = {1,2,3,4,5,6,7,8};
    g_AreaRuntime.work = (void*)sector;
    assert(SYS_LoadExe("logo") == -1 && calls == 10 && !frames);
    calls = 0;
    mode = 1;
    assert(SYS_LoadExe("logo") == -1 && calls == 10 && frames == 10 * EMI_STREAM_TIMEOUT_FRAMES);
    assert(!Fix_DiscIdle(CdReadSync, VSync, 5));
    calls = 0;
    mode = 2;
    assert(SYS_LoadExe("logo") == -1 && calls == 1);
    calls = 0;
    mode = 3;
    assert(SYS_LoadExe("logo") == 0 && calls == 2);
    CD_OnSync(CdlComplete, result);
    assert(g_EmiStream.cd_sync_status == 1 && g_EmiStream.sync_result[7] == 8);
    CD_OnSync(CdlDiskError, NULL);
    assert(g_EmiStream.cd_sync_status == -1 && g_EmiStream.sync_result[7] == 0);
    mode = 0;
    assert(!Fix_VABReady(ready, 0));
    mode = 1;
    assert(!Fix_VABReady(ready, 0));
    mode = 2;
    polls = 0;
    assert(Fix_VABReady(ready, 0) && polls == 3);

    g_EmiStream.ring_slot = -1;
    g_EmiStream.state = 1;
    EMI_LoadCompressed();
    assert(g_EmiReadStatus == 1 && !g_EmiStream.state && !g_EmiStep);
    g_EmiStream.ring_slot = EMI_CALLBACK_SLOT_COUNT;
    g_EmiStream.state = 1;
    EMI_LoadToVRAM();
    assert(g_EmiReadStatus == 1 && !g_EmiStream.state && !g_EmiStep);
    g_EmiVABUploadBusy = 1;
    EMI_VABLoadBody();
    assert(g_EmiReadStatus == 2 && !g_EmiVABUploadBusy && !g_EmiStep);

    g_EmiStream.ring_slot = EMI_CALLBACK_SLOT_COUNT - 1;
    g_EmiLoadArg = 0x02030400;
    EMI_LoadCompressed();
    assert(g_EmiStream.ring_handlers[EMI_CALLBACK_SLOT_COUNT - 1] == g_EmiLoadArg);
    g_EmiStep = 0;
    EMI_LoadToVRAM();
    assert(g_EmiStream.ring_handlers[EMI_CALLBACK_SLOT_COUNT - 1] == 0x02030000);
    EMI_VABLoadBody();
    assert(g_EmiRingStates[EMI_CALLBACK_SLOT_COUNT - 1] == 4 && g_EmiStep == 2);
    return 0;
}
""",
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=address,undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


def test_field_event_progression(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "field-events",
        r"""
#include <assert.h>
#include "overlays/area/area188/13/area188_13.h"
#include "overlays/area/area189/13/area189_13.h"
#include "overlays/scenario/scena11/00/scena11_00.h"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) { assert(address == SCRATCH_PAD); return (uptr)&scratch; }
SaveData g_SaveData;
GameState g_Game;
AreaCamera g_AreaCamera;
AreaMap g_AreaMap;
ScrollActor g_ScrollActor;
Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
Actor* g_ScriptActor;
ScenarioState g_ScenarioState;
MessageState g_UIMessageState;
u8 g_ScriptVars[4], D_8014865F;
AreaCameraMotion g_AreaCameraMotion;
static int arrivals;
static void sway_init(void) { SELF(Actor)->header.mode = 1; }
const Callback g_SceneEntityTypeHandlers[SCENA11_ENTITY_TYPE_HANDLERS_COUNT] = {sway_init};
void Area_CellRefreshGrid(void) {}
u8* Game_SetScriptActive(void) { assert(0); return NULL; }
void Game_RequestAreaChange(u16 area, u32 x, u32 y, u8 facing) {
    assert(area == AREA_ID_MYRIA_STATION_AFTER_SAMPLES);
    assert(x == (arrivals == 0 ? 0x120000 : 0x310000));
    arrivals++;
}
void Area_AnswerBlackShipRoute(void);
"""
        + _extract_fn(
            (ROOT / "src/overlays/area/area186/13/area186_13.c").read_text(),
            "Area_RunLoopElevatorEvent",
        )
        + _extract_fn(
            (ROOT / "src/overlays/area/area189/13/area189_13.c").read_text(),
            "Area_DesertMapLeaderTurn",
        )
        + _extract_fn(
            (ROOT / "src/overlays/scenario/scena11/00/scene_frame.c").read_text(),
            "Scene_BoatSwayUpdate",
        )
        + r"""

int main(void) {
    int step, tick;
    Actor actor = {0};
    for (step = 0; step <= 10; step += 10) {
        g_SaveData.scene_event.step = step;
        g_SaveData.scene_event_timer = 2;
        Area_RunLoopElevatorEvent();
        assert(g_SaveData.scene_event.step == step && g_SaveData.scene_event_timer == 1);
        g_SaveData.scene_event_timer = 0;
        Area_RunLoopElevatorEvent();
        assert(g_SaveData.scene_event.step == step + 1 && g_SaveData.scene_event_timer == 15);
        for (tick = 0; tick < 15; ++tick) Area_RunLoopElevatorEvent();
        assert(g_SaveData.scene_event.step == 0 && g_SaveData.scene_event_timer == 0);
    }
    assert(arrivals == 2);
    g_ScriptActor = &actor;
    g_UIMessageChoice = 2;
    Area_AnswerBlackShipRoute();
    assert(actor.args[0] == 5);
    g_UIMessageChoice = -1;
    Area_AnswerBlackShipRoute();
    assert(g_UIMessageState.request == MESSAGE_NONE && !actor.args[0] && !actor.args[1]);
    SELF_SET(&actor);
    actor.header.mode = GAME_NONE;
    Scene_BoatSwayUpdate();
    assert(actor.header.mode == 1 && g_AreaCameraRefreshCount == 2);

    g_Game.current = &g_Game.members[0];
    actor.direction = 2;
    for (step = -16; step <= 16; step += 32) {
        actor.header.step = 4;
        actor.param.value = step;
        g_AreaCameraAngle.vz = (step / 16 - 16 * step) & ANGLE_MASK;
        for (tick = 0; tick < 16 && actor.header.step == 4; ++tick) Area_DesertMapLeaderTurn();
        assert(actor.header.step == 2 && g_AreaCameraAngle.vz == 0);
    }
    return 0;
}
""",
        ["src/overlays/area/area188/13/area188_13.c"],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


def test_script_and_message_end_states(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "script-end",
        r"""
#include <assert.h>
#include "engine/slus/slus.h"
#include "overlays/battle/battle/03/battle_03.h"

const StepHandlers16 g_UIMessageStepHandlers = {{0}};
const StepHandlers8 g_UIMessageStateStepHandlers = {{UI_MessageRunScript}};
GameAreaState g_GameArea;
AreaLoad* const g_AreaLoads[AREA_COUNT] = {0};
MenuPanelTask g_UIPanelTasks[MENU_PANEL_COUNT];
"""
        + _extract_fn(
            (ROOT / "src/engine/ui/message/ui_message_dispatch_step.c").read_text(),
            "UI_MessageDispatchStep",
        )
        + r"""
MessageState g_UIMessageState;
SaveData g_SaveData;
GameState g_Game;
BattleState g_Battle;
PadState g_PadStates[2];
u16 g_InputMasks[INPUT_SLOT_COUNT];
u8 g_TextVariables[TEXT_VARIABLE_SLOTS][TEXT_VARIABLE_LENGTH];
const u8 g_CharSlot[CHAR_ID_SLOT_COUNT] = {0};
const u8 g_UIMessageSpeedDelays[UI_MESSAGE_SPEED_COUNT] = {0};
const MessageChoiceMotion g_UIMessageChoiceMotions[UI_MESSAGE_CHOICE_MOTION_COUNT] = {{0}};
uptr TestAddress(unsigned long address) { assert(0); return 0; }
void SND_SEPlay(u16 id) { assert(0); }
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
Stats g_BattleCalcStats[BATTLE_CALC_STATS_COUNT];
Offset2S8 g_BattlePanelOffsets[COMBATANT_COUNT][BATTLE_SCROLL_DIR_COUNT];
s8 g_BattlePanelOffsetsY[COMBATANT_COUNT * BATTLE_SCROLL_DIR_COUNT * sizeof(Offset2S8) - 1];
void Battle_CommitCommand(s32 id) { assert(id == 0); }
void Battle_ChooseEnemyAction(u8 slot) { assert(0); }
static int passes, attacks;
static u8 cancel_action(u32 event) {
    assert(event == BOSS_EVENT_ACTION_START);
    g_Battle.action_type = GAME_NONE;
    return 0;
}
static void pass(void) { ++passes; }
static void attack(void) { ++attacks; }
const Callback g_BattleTurnActionSubStepHandlers[BATTLE_TURN_ACTION_SUBSTEP_COUNT] = {pass, attack};

int main(void) {
    u8 script[] = {STRING_WAIT, 'A', STRING_END, STRING_WAIT, 'B', STRING_END};
    u8 insertion[] = {STRING_END};
    g_UIMessageState.request = 10;
    g_UIMessageState.state = 8;
    UI_MessageDispatchState();
    g_UIMessageState.state = 1;
    UI_MessageDispatchState();
    g_UIMessageState.state = 0;
    UI_MessageDispatchAnswerStep();
    assert(g_UIPanelTasks[1].state == 3);
    g_GameArea.area_id = AREA_COUNT;
    UI_MessageUpdateStepCloseChoice();
    g_UIMessageState.step = 0;
    g_UIMessageWindow.step_id = 0x90;
    UI_MessageDispatchStep();
    assert(g_UIMessageState.request == MESSAGE_NONE);
    g_UIMessageState.cursor = script;
    UI_MessageDispatchState();
    assert(g_UIMessageState.state == MESSAGE_STATE_END && g_UIMessageState.index == 1);
    assert(g_UIMessageState.cursor == script + 3);
    g_UIMessageState.flags = FRONTEND_FLAG_TIMER_ACTIVE | FRONTEND_FLAG_NO_INPUT_WAIT;
    g_UIMessageState.state = MESSAGE_STATE_RUN_SCRIPT;
    g_UIMessageState.return_count = 2;
    g_UIMessageState.return_cursor = script;
    g_UIMessageState.cursor = insertion;
    UI_MessageRunScript();
    assert(g_UIMessageState.state == MESSAGE_STATE_END && g_UIMessageState.index == 2);
    assert(g_UIMessageState.cursor == script + 3);
    g_Battle.turn_count = BATTLE_TURN_SLOT_COUNT + 1;
    memset(g_Battle.turn_order, GAME_NONE, sizeof(g_Battle.turn_order));
    g_Battle.turn_order[0] = COMBATANT_COUNT;
    g_Battle.turn_order[1] = 0;
    g_Battle.target_selector = 0x40;
    Battle_TurnNextPick();
    assert(g_Battle.turn_cursor == 2 && g_Battle.active_actor == &g_Game.members[0]);
    assert(!g_Battle.selected_actor);
    Battle_TurnNextPick();
    assert(g_Battle.phase.mode == BATTLE_MODE_ROUND_END);
    g_Battle.phase.sub_step = BATTLE_ACTION_ATTACK;
    Battle_RunTurnAction();
    g_Battle.encounter = 1;
    g_Battle.boss_event_hook = cancel_action;
    Battle_TurnNextStart();
    Battle_RunTurnAction();
    assert(passes == 1 && attacks == 1);
    return 0;
}
""",
        [
            "src/engine/ui/message/ui_message.c",
            "src/overlays/battle/battle/03/battle_commands.c",
        ],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


def test_overlay_menu_transitions(tmp_path: Path, host_psyq_headers: Path) -> None:
    overlays = ROOT / "src/overlays"
    report = (overlays / "commu/commu05/07/fairy_scene.c").read_text()
    fishing = overlays / "area/area030"
    run = _build_and_run_bounds(
        tmp_path,
        "overlay-menus",
        r"""
#include <assert.h>
#include "overlays/commu/commu05/07/commu05_07.h"
#include "overlays/area/area030/05/area030_05.h"
#include "overlays/area/area030/04/area030_04.h"
#include "overlays/menu/bate/00/bate_00.h"
#include "hooks/gameplay.h"
#undef HOOK_FIX
static int trial_fix;
#define HOOK_FIX(id) (trial_fix)

Commu05State g_FairyReportPages;
s8 g_FairyReportPageIndex;
u8 g_FairyDeathCount, g_FairyVillagePendingQueueCount, g_FairyVillageUpdateCount, g_CommuStep;
char g_FairyReportPageFormat[FAIRY_REPORT_PAGE_FMT_LENGTH] = "%d/%d";
SaveData g_SaveData;
BateState g_BateEquipState;
MenuPanelTask g_UIPanelTasks[MENU_PANEL_COUNT];
PadState g_PadStates[2];
u16 g_InputMasks[INPUT_SLOT_COUNT];
u8 g_UITextFormatBuffer[UI_TEXT_FORMAT_BUFFER_SIZE];
u8 s_ShopMode, s_ListCursor, s_ShopDeclined, g_FishingShopStep;
static int score, births, sounds;
static u16 messages[128];
uptr TestAddress(unsigned long address) { return (uptr)messages; }
void UI_TextDraw(s16 x, s16 y, s32 p, u32 count, u8* text) {}
void UI_TextDrawGlyphString(s16 x, s16 y, u32 p, const u8* text) {}
void UI_CursorDraw(u16 x, u16 y, s32 unused) {}
void UI_ModeSet(u16 mode) { assert(mode == UI_MODE_FADE_OUT); }
s32 INPUT_GetRepeatedButtons(s32 buttons) { return buttons; }
void SND_SEPlay(u16 id) { ++sounds; }
u8 Item_GetEquipability(u8 category, u8 item) { return 1; }
void Fairy_DrawReportFrame(u16 x, u16 y) {}
void Fairy_DrawDeathPage(s16 x, s16 y, u8 page) { assert(0); }
void Fairy_DrawBirthPage(s16 x, s16 y, u8 page) { assert(page == 0); ++births; }
void Fairy_DrawUpdatePage(s16 x, s16 y, u8 page) { assert(0); }
void Fishing_DrawWindowFrame(s16 x, u16 y, s16 width, s16 height, u8 mode) {}
void Fishing_ShopDrawTradeList(s32 all) {}
void Fishing_ShopDrawNeeded(void) {}
void Fishing_ShopDrawBackdrop(void) {}
void Fishing_SetDrawMode(s32 graphic, s32 layer) {}
SPRT* Fishing_DrawSprite(s32 icon, s32 layer, s16 x, s16 y) { return NULL; }
s32 Fishing_TotalScore(void) { return score; }
"""
        + _extract_fn(report, "Fairy_CountReportPages")
        + _extract_fn(report, "Fairy_BrowseReport")
        + _extract_fn((fishing / "04/area030_04.c").read_text(), "Fishing_DrawRank")
        + _extract_fn(
            (fishing / "05/area030_05.c").read_text(), "Fishing_ShopConfirmAllInput"
        )
        + _extract_fn(
            (overlays / "menu/bate/00/equip_windows.c").read_text(),
            "Menu_BateSetEquipability",
        )
        + r"""
int main(void) {
    int i;
    g_InputMasks[FISHING_INPUT_CAST] = 1;
    g_InputMasks[FISHING_INPUT_CANCEL] = 2;
    Fairy_CountReportPages();
    Fairy_BrowseReport();
    assert(g_CommuStep == 2 && !births);
    g_CommuStep = 0;
    g_FairyVillagePendingQueueCount = 1;
    Fairy_CountReportPages();
    Fairy_BrowseReport();
    assert(g_CommuStep == 1 && births == 1);

    s_ShopMode = 2;
    s_ListCursor = FISHING_SHOP_CURSOR_LOCKED | 3;
    g_PadStates[0].pressed = 3;
    Fishing_ShopConfirmAllInput();
    assert(s_ShopMode == 1 && s_ListCursor == 3 && sounds == 1 && !g_FishingShopStep);
    s_ShopMode = 2;
    s_ShopDeclined = 0;
    g_PadStates[0].pressed = 1;
    Fishing_ShopConfirmAllInput();
    assert(s_ShopMode == 2 && g_FishingShopStep == 1);

    for (i = 0; i < FISHING_RANK_COUNT; ++i) {
        score = g_FishingRankThresholds.thresholds[i] - 1;
        Fishing_DrawRank(0, 0);
        assert(g_FishingRank == i);
        if (i + 1 < FISHING_RANK_COUNT) {
            ++score;
            Fishing_DrawRank(0, 0);
            assert(g_FishingRank == i + 1);
        }
    }
    score = 65535;
    Fishing_DrawRank(0, 0);
    assert(g_FishingRank == FISHING_RANK_COUNT - 1);

    g_SaveData.characters[MENU_BATE_CHARACTER_RECORD].equip.accessories[0] = 7;
    g_SaveData.characters[MENU_BATE_CHARACTER_RECORD].equip.accessories[1] = 8;
    g_UIPanelTasks[0].flags = 9;
    g_UIPanelTasks[1].v.selection.cursor = EQUIP_SLOT_COUNT;
    Menu_BateSetEquipability();
    assert(g_BateEquipState.equipped_items[EQUIP_SLOT_ACCESSORY_1] == 0);
    g_UIPanelTasks[1].v.selection.cursor = EQUIP_SLOT_WEAPON;
    Menu_BateSetEquipability();
    assert(g_BateEquipState.equipped_items[EQUIP_SLOT_ACCESSORY_1] == 8);
    trial_fix = 1;
    Menu_BateSetEquipability();
    assert(g_BateEquipState.equipped_items[EQUIP_SLOT_ACCESSORY_1] == 7);
    assert(g_BateEquipState.equipped_items[EQUIP_SLOT_ACCESSORY_2] == 8);
    assert(g_BateEquipState.equipped_items[EQUIP_SLOT_WEAPON] == 9);
    return 0;
}
""",
        ["src/overlays/area/area030/04/fishing_anchors.c"],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stderr


_VOYAGE_HARNESS = """\
#include <assert.h>
#include "overlays/scenario/scena11/00/scena11_00.h"

GameState g_Game;
ScenarioState g_ScenarioState;
u8 g_ScriptVars[SCRIPT_VAR_COUNT];
static u32 flags[2];
u32* g_SceneFlags = flags;

void Scene_RunBoatVoyage(void) {}
void Scene_RunBoatArrival(void) {}
void Scene_ShisuIngredientsRun(void) {}
void Scene_IngredientHuntRun(void) {}
void Scene_CafeRun(void) {}
void Scene_RunParchShisu(void) {}
void Scene_ModeIdleSlot7(void) {}
void __wrap_Scene_RunMarinerVoyage(void) {}
void __wrap_Scene_RunVoyageEnd(void) { g_ScriptVars[0]++; }

int main(void) {
    Scene_BeginVoyageTalk();
    Scene_ModeRun();
    assert(g_ScriptVars[0] == 1);

    Scene_StartDeckEvent();
    Scene_ModeRun();
    assert(g_ScenarioState.step == 2 && g_ScenarioState.sub_step == 0);
    assert(SYS_TestFlag(flags, 5));
    Scene_ResetDeckEvent();
    Scene_ModeRun();
    assert(g_ScenarioState.step == 11 && g_ScenarioState.sub_step == 2);

    Scene_StartSeaEvent();
    Scene_ModeRun();
    assert(g_ScenarioState.step == 3 && g_ScenarioState.sub_step == 10);
    Scene_ResumeSeaEvent();
    Scene_ModeRun();
    assert(g_ScenarioState.step == 3 && g_ScenarioState.sub_step == 10);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires host gcc")
def test_voyage_steps_reach_retail_handlers(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "voyage-steps",
        _VOYAGE_HARNESS,
        [
            "src/overlays/scenario/scena11/00/scene_frame.c",
            "src/overlays/scenario/scena11/00/scenario_triggers.c",
            "src/engine/state/mode/game_script_active.c",
            "src/engine/sys/flags/flags.c",
        ],
        host_psyq_headers,
        extra_flags=["-Wl,--wrap=Scene_RunMarinerVoyage,--wrap=Scene_RunVoyageEnd"],
    )
    assert run.returncode == 0, run.stdout + run.stderr


_BAND_HARNESS = """\
#include <assert.h>
#include "overlays/scenario/sce10eff/00/band_effect.c"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}
SpawnedActor g_SpawnedActors[ACTOR_SLOT_COUNT];
SceneBandEffect* g_SceneBandParent;
GameState g_Game;
SaveData g_SaveData;
ScenarioState g_ScenarioState;
AreaCamera g_AreaCamera;
u8 g_SceneActiveCamSlot, g_ScriptVars[SCRIPT_VAR_COUNT];
u32* g_SceneFlags;
const BGMTrack g_BGMTracks[BGM_TRACK_COUNT];
Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
Thread g_SysThreads[SYS_THREAD_COUNT];
void Scene_RunMineWages(void);
void UI_MessageStartArea(s32 id) { assert(0); }
s32 Party_AddZenny(s32 amount, s32 skip) { assert(0); return 0; }
void Game_RequestAreaChange(u16 area, u32 x, u32 y, u8 facing) { assert(0); }
void Scene_OgreRoadRun(void);
void SND_StartDecrescendo(s32 group, s16 seq, s16 vol, s32 time) { assert(0); }
void SND_BGMFadeOut(u8 id, s32 level, s32 shape) { assert(0); }
s32 Scene_SetupParty(u32 scene) { return 0; }
void Game_BattleStartEncounter(s32 x, s32 y, s32 mode) { assert(mode == 0x21); }
void Game_BattleStartScripted(u8 mode) { assert(0); }
void Game_ClearScriptActive(void) { assert(0); }
void SYS_SetFlag(void* bits, u32 id) { assert(0); }
void SND_SEPlay(u16 id) { (void)id; }

int main(void) {
    int available, i;
    assert(SCENE_SPAWNED_FLAGS(GAME_NONE) == 0);
    assert(SCENE_SPAWNED_FLAGS(-1) == 0);
    assert(SCENE_SPAWNED_FLAGS(ACTOR_SLOT_COUNT) == 0);
    for (available = 0; available <= 9; available++) {
        SpawnedActor parent = {0};
        SceneBandEffect* effect = (SceneBandEffect*)&parent;
        SELF_SET(&parent);
        parent.header.flags = ACTOR_FLAG_IN_USE;
        for (i = 0; i < ACTOR_SLOT_COUNT; i++) {
            g_SpawnedActors[i].header.flags = i < available ? 0 : ACTOR_FLAG_IN_USE;
        }
        Scene_EffectBegin();
        assert(effect->mode == 1 && effect->ticker == 9 - available);
        for (i = 0; i < available; i++) {
            assert(SCENE_SPAWNED_FLAGS(i) == ACTOR_FLAG_IN_USE);
            assert(g_SpawnedActors[i].type == 0x69);
            Scene_EffectEnd();
            assert(parent.header.flags == ACTOR_FLAG_IN_USE);
            effect->ticker++;
        }
        Scene_EffectEnd();
        assert(parent.header.flags == 0);
    }
    /* Ogre Road advances past three camera waits even with a full actor pool. */
    g_ScenarioState.sub_step = 2;
    g_ScriptVars[0] = 1;
    for (i = 3; i <= 6; i++) {
        Scene_OgreRoadRun();
        assert(g_SceneActiveCamSlot == GAME_NONE && g_ScenarioState.sub_step == i);
    }
    assert(g_ScriptVars[0] == 4);

    g_ScenarioState.sub_step = 2;
    g_ScriptVars[3] = ACTOR_COUNT - 1;
    Scene_RunMineWages();
    assert(g_ScenarioState.sub_step == 2);
    g_Actors[ACTOR_COUNT - 1].header.flags = ACTOR_FLAG_OFFSCREEN;
    Scene_RunMineWages();
    assert(g_ScenarioState.sub_step == 0);
    g_ScenarioState.sub_step = 2;
    g_ScriptVars[3] = GAME_NONE;
    Scene_RunMineWages();
    assert(g_ScenarioState.sub_step == 0);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires host gcc")
def test_band_waits_only_for_spawned_parts(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "band-slots",
        _BAND_HARNESS,
        [
            "src/engine/actor/task/actor_spawned.c",
            "src/overlays/scenario/scena08/00/ogre_road.c",
            "src/overlays/scenario/scena08/00/dauna_mine_worker.c",
        ],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stdout + run.stderr


_SCENARIO_ROW_HARNESS = """\
#include <assert.h>
#include "overlays/scenario/scena01/00/scena01_00.h"

ScenarioState g_ScenarioState;
SaveData g_SaveData;
static int calls;
static void hit(void) { calls++; }
static void actor_hit(void* record, void* flags) { calls++; }
static const Callback run_row[15] = {[13] = hit, [14] = hit};
static const Callback dispatch_row[11] = {[9] = hit, [10] = hit};
const Callback* const g_ScenarioRunHandlers[SCENARIO_COUNT] = {[9] = run_row};
const Callback* const g_ScenarioDispatchHandlers[SCENARIO_COUNT] = {[9] = dispatch_row};
SceneActorCallback g_SceneWoodsActorHandlers[SCENA01_WOODS_ACTOR_HANDLERS_COUNT] = {[17] = actor_hit};
static ScenarioHandlers chapter = {.record = Scene_DispatchWoodsActor};
ScenarioHandlers* g_ScenarioHandlers[SCENARIO_COUNT] = {[1] = &chapter};
void Scene_DispatchObject(Actor* record) { assert(0); }

int main(void) {
    Actor actor = {0};

    /* The factory uses the last column of both tables. Poison the next slot. */
    g_ScenarioState.scenario_id = SCENARIO_HIDDEN_FACTORY;
    Scene_RunScenario(0x10D);
    Game_ScenarioDispatch(9);
    assert(calls == 2);
    Scene_RunScenario(14);
    Game_ScenarioDispatch(10);
    assert(calls == 2);
    Scene_RunScenario(0);
    g_ScenarioState.scenario_id = -1;
    Game_ScenarioDispatch(0);
    Scene_RunScenario(0);

    g_ScenarioState.scenario_id = SCENARIO_CEDAR_WOODS;
    Scene_RunScenario(0);
    Game_ScenarioDispatchRecord(NULL);
    actor.callback_index = 17;
    Game_ScenarioDispatchRecord(&actor);
    assert(actor.callback_index == GAME_NONE);
    Game_ScenarioDispatchRecord(&actor);
    assert(calls == 3);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires host gcc")
def test_scenario_row_bounds(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "scenario-rows",
        _SCENARIO_ROW_HARNESS,
        [
            "src/engine/state/mode/game_scenario_dispatch.c",
            "src/engine/state/mode/game_scenario_update.c",
            "src/engine/state/scene/scene_run_scenario.c",
            "src/overlays/scenario/scena01/00/scenario_triggers.c",
        ],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stdout + run.stderr


_ROUTE_MOTION = """\
#include <assert.h>
#include "overlays/scenario/scena06/00/scenario_triggers.c"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) { assert(address == SCRATCH_PAD); return (uptr)&scratch; }
AreaCamera g_AreaCamera;
AreaCameraMotion g_AreaCameraMotion;
ScrollActor g_ScrollActor;
Vec3S32 g_CameraOrbitOrigin, g_CameraOrbitStep;
s32 g_CameraAngleStepFrames;
const u8 g_RouteSpeedScale[ROUTE_SPEED_SCALE_COUNT] = {0, 1, 2, 4, 8, 16};
const Offset2 g_FacingOffsets[FACING_COUNT] = {[FACING_RIGHT] = {2048, 0}};
s16 Area_HeightSample(s32 x, s32 y) { return 0; }
s32 Area_HeightGet(s32 x, s32 y, u8 mode) { assert(mode < FACING_COUNT); return 0; }
void Actor_ApplyVelocity(void) {}
u32 Script_Request(u8 index) { return 0; }

static int calls;
static void climb(void) { calls++; }
const Callback g_PartyLadderUpStepHandlers[PARTY_LADDER_UP_STEP_COUNT] = {climb};
const Callback g_PartyLadderDownStepHandlers[PARTY_LADDER_DOWN_STEP_COUNT] = {climb};

int main(void) {
    Actor actor = {0};
    Actor entry = {0};
    ScriptState* route = &g_ScrollActor.script_state;
    SELF_SET(&actor);

    route->move_mode = 5;
    assert(Camera_StepAngle(45, 2));
    route->move_mode = 255;
    assert(Camera_StepAngle(45, 2));
    assert(!Camera_StepAngle(45, 2));
    assert(g_AreaCamera.angle.vz == 512);
    assert(!Camera_StepAngle(90, 1));
    assert(g_AreaCamera.angle.vz == 1024);
    route->move_mode = 3;
    assert(!Camera_StepAngle(45, -1));
    assert(g_AreaCamera.angle.vz == 512);

    route->steps = 2;
    Area_SetFacingOffsetX(FACING_RIGHT);
    assert(g_PartyX == 65536 && g_AreaCameraSpeed == 32);
    Area_SetFacingOffsetX(FACING_COUNT);
    route->move_mode = 255;
    Area_SetFacingOffsetX(FACING_RIGHT);
    assert(g_PartyX == 65536);
    route->move_mode = 3;
    Area_MoveActorRoute(route, FACING_COUNT);
    assert(actor.timer == 0);
    Area_MoveActorRoute(route, FACING_RIGHT);
    assert(actor.timer == 4 && actor.vel.x == 8192);

    Party_LadderUpRun();
    Party_LadderDownUpdate();
    actor.vars[1] = 255;
    Party_LadderUpRun();
    Party_LadderDownUpdate();
    assert(calls == 2);
    assert(!Scene_StepJumpMove(&entry, 0, 0, 0, 0, GAME_NONE, 0));
    actor.vars[1] = 0;
    assert(!Scene_StepJumpMove(NULL, 0, 0, 0, 0, GAME_NONE, 0));
    entry.vars[1] = 5;
    assert(Scene_StepJumpMove(&entry, 1, 0, 0, 0, GAME_NONE, 0));
    assert(actor.vars[1] == 1 && actor.counter == 1);
    assert(Scene_StepJumpMove(&entry, 1, 0, 0, 0, GAME_NONE, 0));
    assert(actor.vars[1] == 2);
    assert(!Scene_StepJumpMove(&entry, 1, 0, 0, 0, GAME_NONE, 0));
    assert(actor.vars[1] == 0);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires host gcc")
def test_route_motion(tmp_path: Path, host_psyq_headers: Path) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "route-motion",
        _ROUTE_MOTION,
        [
            "src/engine/camera/camera_turn.c",
            "src/engine/area/map/area_scroll_start.c",
            "src/engine/area/map/area_move_route.c",
            "src/engine/party/party/party_script_walk.c",
            "src/overlays/scenario/scena06/00/rhapala_dock.c",
        ],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stdout + run.stderr


_BATTLE_EQUIP_IMMUNITY = """\
#include <assert.h>
#include <string.h>
#include "overlays/battle/battle/15/battle_15.h"

GameState g_Game;
SaveData g_SaveData;
BattleState g_Battle;
EnemyBattler g_BattleEnemyBattlers[8];
BattleEffect g_BattleEffects[BATTLE_EFFECT_COUNT];
volatile Ability g_Abilities[ABILITY_COUNT];
Stats g_BattleCalcStats[BATTLE_CALC_STATS_COUNT];
static ScratchPad scratch;
uptr TestAddress(unsigned long address) { assert(address == SCRATCH_PAD); return (uptr)&scratch; }
void Battle_StartStatusFade(u32 status) { (void)status; }
void GFX_PaletteFreeFadeTarget(void* target) { (void)target; }
void Battle_RestoreQueuedItem(u32 slot) { (void)slot; }
void Battle_CancelTurn(u8 slot) { (void)slot; }

#include "overlays/battle/battle/15/battle_item_effects.c"

int main(void) {
    /* 1. NULL g_Game.current on enemy and player slots must never deref NULL. */
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_Battle, 0, sizeof(g_Battle));
    memset((u8*)g_BattleEnemyBattlers, 0, sizeof(g_BattleEnemyBattlers));
    g_Game.current = NULL;
    assert(Battle_LacksAccessory(0, 9) == true);
    assert(Battle_LacksAccessory(3, 9) == true);
    assert(Battle_LacksArmor(0, 0x2B) == 1);
    assert(Battle_LacksArmor(3, 0x2B) == 1);
    assert(Battle_LacksArmor(7, 0x2B) == 1);
    assert(Battle_LacksHelmet(0, 0x2B) == 1);
    assert(Battle_LacksHelmet(3, 0x2B) == 1);
    assert(Battle_LacksHelmet(7, 0x2B) == 1);
    Battle_AddStatus(3, STATUS_BLIND);
    assert((g_BattleEnemyBattlers[0].status & STATUS_BLIND) != 0);

    /* 2. 64-bit struct-offset canary: chr.name[0..1] must NOT spoof helmet/armor. */
    g_Game.current = &g_Game.members[0];
    g_Game.members[0].chr.name[0] = 0x2B;
    g_Game.members[0].chr.name[1] = 0x2B;
    g_Game.members[0].chr.equip.helmet = 0;
    g_Game.members[0].chr.equip.armor = 0;
    assert(Battle_LacksHelmet(0, 0x2B) == 1);
    assert(Battle_LacksArmor(0, 0x2B) == 1);
    Battle_AddStatus(0, STATUS_BLIND);
    assert((g_Game.members[0].chr.status & STATUS_BLIND) != 0);

    /* 3. Sun Mask (0x2B) alone blocks STATUS_BLIND; armor and accessory=9 work independently. */
    g_Game.members[0].chr.status = 0;
    g_Battle.pending_status = 0;
    g_Game.members[0].chr.name[0] = 0;
    g_Game.members[0].chr.name[1] = 0;
    g_Game.members[0].chr.equip.helmet = 0x2B;
    g_Game.members[0].chr.equip.armor = 0x19;
    g_Game.members[0].chr.equip.accessories[0] = 0;
    g_Game.members[0].chr.equip.accessories[1] = 0;
    assert(Battle_LacksHelmet(0, 0x2B) == 0);
    assert(Battle_LacksArmor(0, 0x19) == 0);
    assert(Battle_LacksAccessory(0, 9) == true);
    Battle_AddStatus(0, STATUS_BLIND);
    assert((g_Game.members[0].chr.status & STATUS_BLIND) == 0);

    /* 4. Accessory=9 alone blocks STATUS_BLIND when helmet=0. */
    g_Game.members[0].chr.status = 0;
    g_Battle.pending_status = 0;
    g_Game.members[0].chr.equip.helmet = 0;
    g_Game.members[0].chr.equip.accessories[1] = 9;
    assert(Battle_LacksHelmet(0, 0x2B) == 1);
    assert(Battle_LacksAccessory(0, 9) == false);
    Battle_AddStatus(0, STATUS_BLIND);
    assert((g_Game.members[0].chr.status & STATUS_BLIND) == 0);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires host gcc")
def test_battle_equip_immunity_null_and_enemy_guards(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "battle-equip-immunity",
        _BATTLE_EQUIP_IMMUNITY,
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stdout + run.stderr


_ENDING_ROLL_BOUNDS = """\
#include <assert.h>
#include <string.h>
#include "overlays/scenario/scena17/00/scena17_00.h"

static u8 prim_buf[4096];
u8* g_GfxPrimCursor = prim_buf;
Thread g_SysThreads[SYS_THREAD_COUNT];
ScenarioState g_ScenarioState;

static int xa_idle;
static int ui_mode_calls;
static u16 last_ui_mode;
static int glyph_draws;
static int logo_draws;
static SPRT* pending_logo;
static s16 last_logo_y;

u8 SND_XAIsIdle(void) { return (u8)xa_idle; }
void SetSprt16(SPRT_16* p) {
    (void)p;
    glyph_draws++;
}
void SetSprt(SPRT* p) {
    logo_draws++;
    pending_logo = p;
}
int GetGraphType(void) { return 0; }
void SetDrawMode(DR_MODE* p, int dfe, int dtd, int tpage, RECT* tw) {
    (void)p;
    (void)dfe;
    (void)dtd;
    (void)tpage;
    (void)tw;
}
void UI_ModeSet(u16 mode) {
    ui_mode_calls++;
    last_ui_mode = mode;
    g_SysThreads[2].state = 1;
}
void GFX_AddPrim(u32 layer, u32 size) {
    (void)size;
    assert(layer == GFX_LAYER_UI);
    if (pending_logo != NULL) {
        last_logo_y = pending_logo->y0;
        pending_logo = NULL;
    }
    g_GfxPrimCursor = prim_buf;
}

#include "overlays/scenario/scena17/00/scena17_00.c"
/* ENDING_ROLL_DATA */

int main(void) {
    int frame;

    /* 1. Line 344 scroll 21 advances to sentinel 345 and draws trailing index 350 ("   Presented by @"). */
    memset((u8*)g_SysThreads, 0, sizeof(g_SysThreads));
    memset((u8*)&g_ScenarioState, 0, sizeof(g_ScenarioState));
    g_EndingRollLine = 344;
    g_EndingRollScroll = 21;
    glyph_draws = 0;
    logo_draws = 0;
    last_logo_y = -1;
    assert(Scene_UpdateEndingRoll() == 0);
    assert(g_EndingRollLine == 345 && g_EndingRollScroll == 0);
    assert(glyph_draws == 11 && logo_draws == 1 && last_logo_y == 6 * 22 - 21);

    /* 2. At sentinel line 345 with XA still playing, loop must not read index 360 yet still draw index 350 at y=110. */
    g_ScenarioState.step = 1;
    xa_idle = 0;
    ui_mode_calls = 0;
    glyph_draws = 0;
    logo_draws = 0;
    last_logo_y = -1;
    Scene_WaitEndingXA();
    assert(g_EndingRollLine == 345 && g_EndingRollScroll == 0);
    assert(g_ScenarioState.step == 1 && ui_mode_calls == 0);
    assert(glyph_draws == 11 && logo_draws == 1 && last_logo_y == 5 * 22);

    /* 3. Once XA finishes at line 345, fade starts and step advances to Scene_EndingRollRun. */
    xa_idle = 1;
    glyph_draws = 0;
    logo_draws = 0;
    last_logo_y = -1;
    Scene_WaitEndingXA();
    assert(ui_mode_calls == 1 && last_ui_mode == UI_MODE_LONG_FADE_OUT);
    assert(g_ScenarioState.step == 2 && g_SysThreads[2].state == 1);
    assert(glyph_draws == 11 && logo_draws == 1 && last_logo_y == 5 * 22);

    /* 4. During fade, Scene_EndingRollRun calls Scene_UpdateEndingRoll() every frame without OOB. */
    for (frame = 0; frame < 3; frame++) {
        glyph_draws = 0;
        logo_draws = 0;
        last_logo_y = -1;
        Scene_EndingRollRun();
        assert(g_ScenarioStagedActorSlot == 0 && g_ScenarioState.step == 2);
        assert(glyph_draws == 11 && logo_draws == 1 && last_logo_y == 5 * 22);
    }

    /* 5. When fade completes, Scene_EndingRollRun advances the ending stage and resets step. */
    g_SysThreads[2].state = 0;
    Scene_EndingRollRun();
    assert(g_ScenarioStagedActorSlot == 1 && g_ScenarioState.step == 0);

    /* 6. Out-of-bounds line indices return finished cleanly with zero draws. */
    g_EndingRollLine = SCENA17_ENDING_ROLL_TEXT_BYTES;
    glyph_draws = 0;
    logo_draws = 0;
    assert(Scene_UpdateEndingRoll() == 1);
    assert(glyph_draws == 0 && logo_draws == 0);

    g_EndingRollLine = SCENA17_ENDING_ROLL_TEXT_BYTES + 40;
    assert(Scene_UpdateEndingRoll() == 1);
    assert(glyph_draws == 0 && logo_draws == 0);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires host gcc")
def test_ending_roll_bounds(tmp_path: Path, host_psyq_headers: Path) -> None:
    overlay_data = (
        ROOT / "src/overlays/scenario/scena17/00/overlay_data_2.c"
    ).read_text(encoding="utf-8")
    start = overlay_data.index("/* D_801F97DC */")
    end = overlay_data.index("/* D_801F9DBC */")
    tail = overlay_data.index("/* D_801F9DD0 */")
    roll_data = overlay_data[start:end] + "\n" + overlay_data[tail:]
    harness = _ENDING_ROLL_BOUNDS.replace("/* ENDING_ROLL_DATA */", roll_data)
    run = _build_and_run_bounds(
        tmp_path,
        "ending-roll-bounds",
        harness,
        [],
        host_psyq_headers,
        extra_flags=["-fsanitize=address,undefined", "-fno-sanitize-recover=all"],
    )
    assert run.returncode == 0, run.stdout + run.stderr


_CALL_INDIRECT_UBSAN = """\
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include "engine/game/00/game_00.h"
#include "match/scene.h"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

static int s_area_script_calls;
static int s_area_action_calls;
static int s_fade_white_calls;
static int s_fade_black_calls;
static int s_scene_0_calls;
static int s_scene_1_calls;
static int s_scene_2_calls;
static Actor* s_last_actor;

static void TestAreaScript(void) { s_area_script_calls++; }
static void TestAreaAction(void) { s_area_action_calls++; }
static void TestFadeWhiteStep(void) { s_fade_white_calls++; }
static void TestFadeBlackStep(void) { s_fade_black_calls++; }

static void TestScene0(void) { s_scene_0_calls++; }
static void TestScene1(Actor* a) { s_scene_1_calls++; s_last_actor = a; }
static s32  TestScene2(void* a, void* f) { (void)f; s_scene_2_calls++; s_last_actor = (Actor*)a; return 1; }

SCENE_ACTOR_THUNK_0(TestScene0);
SCENE_ACTOR_THUNK_1(TestScene1, Actor*);
SCENE_ACTOR_THUNK_2(TestScene2, void*);

static SceneActorCallback s_TestSceneTable[3] = {
    SCENE_ACTOR_BIND(TestScene0),
    SCENE_ACTOR_BIND(TestScene1),
    SCENE_ACTOR_BIND(TestScene2),
};

GameState g_Game;
GameAreaState g_GameArea;
SaveData g_SaveData;
Thread g_SysThreads[SYS_THREAD_COUNT];
Actor* g_CurrentActor;
Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
SpawnedActor g_SpawnedActors[ACTOR_SLOT_COUNT];
u8 g_TextVariables[16][0x20];
char g_AreaActionFindFormat[AREA_ACTION_FIND_FORMAT_SIZE];
AreaRuntimePointers g_AreaRuntime;
PaletteFade g_PaletteFades[PALETTE_FADE_COUNT];
static Callback s_area_scripts[2] = {TestAreaScript, NULL};
static AreaLoad s_area_load;
#undef g_AreaLoads
AreaLoad* const g_AreaLoads[AREA_COUNT] = {&s_area_load};

PORT(const) Callback g_AreaActions[AREA_ACTION_COUNT] = {
    TestAreaAction, TestAreaAction, TestAreaAction, TestAreaAction, TestAreaAction,
    TestAreaAction, TestAreaAction, TestAreaAction, TestAreaAction, TestAreaAction,
    TestAreaAction,
};
PORT(const) Callback g_GameFadeWhiteStepHandlers[GAME_FADE_WHITE_STEP_COUNT] = {
    TestFadeWhiteStep, TestFadeWhiteStep,
};
PORT(const) Callback g_GameFadeBlackStepHandlers[GAME_FADE_BLACK_STEP_COUNT] = {
    TestFadeBlackStep, TestFadeBlackStep,
};

void UI_MessageRequest(s32 id) { (void)id; }
void GFX_PaletteFreeFade(u8 slot) { (void)slot; }
s32 GFX_PaletteAllocFade(void* target, s32 r, s32 g, s32 b, s32 step) {
    (void)target; (void)r; (void)g; (void)b; (void)step;
    return 0;
}
void Script_DispatchSelector(u8 selector) { (void)selector; }
void Actor_SpawnSceneActor(s8 actor_slot) { (void)actor_slot; }
s32 Party_AddZenny(s32 amount, s32 skip_earned) { (void)amount; (void)skip_earned; return 0; }
void Actor_SpawnToss(u8 source_slot) { (void)source_slot; }

#include "engine/area/action/area_action_run.c"
#include "engine/state/mode/game_fade.c"
#include "engine/actor/motion/actor_route_wait.c"

PORT(const) ActorModeCallback g_ActorModeHandlers[ACTOR_MODE_COUNT] = {
    [ACTOR_MODE_ROUTE_WAIT] = Actor_RunRouteWait,
    [ACTOR_MODE_FADE_WHITE] = Game_FadeDispatchWhite,
    [ACTOR_MODE_FADE_BLACK] = Game_FadeDispatchBlack,
};

int main(void) {
    Actor actor = {0};
    ScriptState state = {0};
    u8 stream[4] = {0, 0, 0, 0};
    u32 flags[4] = {0};

    s_area_load.area_scripts = s_area_scripts;
    g_GameArea.area_id = 0;
    g_CurrentActor = &actor;
    SELF_SET((u8*)&actor);

    /* 1. Script_CallArea calls void(void) area script without function-type UB. */
    Script_CallArea(&s_area_load, &state, stream);
    assert(s_area_script_calls == 1);

    /* 2. AreaAction_Run calls both area_scripts and g_AreaActions without UB. */
    GAME_WORK_AREA_PTR->action_index = 0;
    AreaAction_Run(0);
    assert(s_area_script_calls == 2);
    GAME_WORK_AREA_PTR->action_index = 127;
    AreaAction_Run(0);
    assert(s_area_action_calls == 1);

    /* 3. A route waits one tick, requests its script and resumes the saved mode. */
    actor.header.mode = ACTOR_MODE_ROUTE_WAIT;
    actor.vars[0] = ACTOR_MODE_ROUTE;
    actor.timer_75 = 1;
    Actor_DispatchMode(actor.header.mode);
    assert(!actor.timer_75 && (actor.interaction_flags & ACTOR_INTERACTION_SCRIPT_REQUEST));
    Actor_DispatchMode(actor.header.mode);
    assert(actor.header.mode == ACTOR_MODE_ROUTE);
    Actor_DispatchMode(ACTOR_MODE_FADE_WHITE);
    Actor_DispatchMode(ACTOR_MODE_FADE_BLACK);
    assert(s_fade_white_calls == 1 && s_fade_black_calls == 1);

    /* 4. Scenario actor thunks adapt 0-arg, 1-arg(Actor*), and 2-arg(s32) cleanly. */
    s_TestSceneTable[0](&actor, flags);
    s_TestSceneTable[1](&actor, flags);
    assert(s_last_actor == &actor);
    s_last_actor = NULL;
    s_TestSceneTable[2](&actor, flags);
    assert(s_scene_0_calls == 1 && s_scene_1_calls == 1 && s_scene_2_calls == 1);
    assert(s_last_actor == &actor);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("clang"), reason="requires host clang")
def test_wasm_call_indirect_dispatch_safety(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    run = _build_and_run_bounds(
        tmp_path,
        "call-indirect-ubsan",
        _CALL_INDIRECT_UBSAN,
        [],
        host_psyq_headers,
        compiler="clang",
        extra_flags=[
            "-fsanitize=function,address,undefined",
            "-fno-sanitize-recover=all",
            "-Wcast-function-type",
            "-Wcast-function-type-strict",
        ],
    )
    assert run.returncode == 0, run.stdout + run.stderr


_FAIRY_REPORT_UBSAN = """\
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "overlays/commu/commu05/07/fairy_scene.c"

static ScratchPad s_scratch;
static u8 s_text_arena[0x4000];
uptr TestAddress(unsigned long address) {
    if (address == SCRATCH_PAD) {
        return (uptr)&s_scratch;
    }
    return (uptr)s_text_arena;
}

SaveData g_SaveData;
FairyVillageUpdate g_FairyVillageUpdates[FAIRY_VILLAGE_UPDATE_COUNT];
u8 g_FairyVillageUpdateCount;
u8 g_TextVariables[16][0x20];

static int s_draw_calls;
void UI_TextDraw(s16 x, s16 y, s32 palette, u32 byte_count, u8* text) {
    (void)x; (void)y; (void)palette; (void)byte_count; (void)text;
    s_draw_calls++;
}

int main(void) {
    memcpy(g_SaveData.fairy_saved_names[FAIRY_JOB_COUNT - 1], "FAIRY", FAIRY_NAME_LENGTH);
    g_FairyVillageUpdateCount = 2;
    g_FairyVillageUpdates[0].type = 200;
    g_FairyVillageUpdates[0].fairy = 200;
    g_FairyVillageUpdates[1].type = 1;
    g_FairyVillageUpdates[1].fairy = FAIRY_JOB_COUNT - 1;

    Fairy_DrawUpdatePage(0x28, 0x28, 0);
    assert(s_draw_calls == 3);
    assert(memcmp(g_TextVariables[0], "FAIRY\\0", 6) == 0);
    return 0;
}
"""

_SOUND_BGM_UBSAN = """\
#include <assert.h>
#include <stdlib.h>
#include "engine/sound/sound.c"

static ScratchPad s_scratch;
uptr TestAddress(unsigned long address) {
    (void)address;
    return (uptr)&s_scratch;
}

SaveData g_SaveData;
const BGMTrack g_BGMTracks[BGM_TRACK_COUNT] = {{0x123, 0, 0}};
s8 g_SelectionEffectVoices[SND_SLOT_COUNT] = {0, -1, -1, -1, -1, -1, -1};
u16 g_SndBGMCueLevel;
u16 g_SndBGMVolumeA;
u16 g_SndBGMVolumeB;
u16 D_8018B418;
u16 D_8018B41A;

static int s_emi_loads;
static int s_sep_stops;
void EMI_ArchiveLoad(u32 id) { (void)id; s_emi_loads++; }
void SsSepStop(s16 sep, s16 seq) { (void)sep; (void)seq; s_sep_stops++; }
void SsSepSetVol(s16 sep, s16 seq, s16 l, s16 r) { (void)sep; (void)seq; (void)l; (void)r; }
void SsSepPlay(s16 sep, s16 seq, char mode, s16 loops) { (void)sep; (void)seq; (void)mode; (void)loops; }
void SsSepSetCrescendo(s16 sep, s16 seq, s16 vol, s32 time) { (void)sep; (void)seq; (void)vol; (void)time; }
void SsSepSetDecrescendo(s16 sep, s16 seq, s16 vol, s32 time) { (void)sep; (void)seq; (void)vol; (void)time; }
s32 csqrt(s32 x) { (void)x; return 0; }

int main(void) {
    g_SaveData.snd_bgm_id = BGM_NONE;
    assert(SND_BGMRequest(BGM_NONE) == 0);
    assert(s_emi_loads == 0);
    SND_BGMPlay(BGM_NONE, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
    SND_BGMFadeOut(BGM_NONE, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
    SND_SeqStop(0xFF, 0);
    assert(s_sep_stops == 0);

    assert(SND_BGMRequest(0) == 1);
    assert(s_emi_loads == 1);
    SND_SeqStop(0, 0);
    assert(s_sep_stops == 1);
    return 0;
}
"""

_FAIRY_BGM_NONE_UBSAN = """\
#include <assert.h>
#include <stdlib.h>
#include "overlays/commu/commu00/00/fairy_events.c"

static ScratchPad s_scratch;
uptr TestAddress(unsigned long address) {
    (void)address;
    return (uptr)&s_scratch;
}

SaveData g_SaveData;
GameState g_Game;
GameAreaState g_GameArea;
Thread g_SysThreads[SYS_THREAD_COUNT];
const BGMTrack g_BGMTracks[BGM_TRACK_COUNT] = {{0x123, 0, 0}};
u8* g_FairyActiveActor;
Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
ShopStock g_GameShopStock[SHOP_COUNT];
u8 g_TextVariables[16][0x20];
u8 g_FairyDeathCount;
u8 g_FairyVillagePendingQueueCount;
u8 g_FairyVillageUpdateCount;
u8 g_GfxPalettePending;
u8 g_CommuStep;
u8 g_CommuSubStep;
u8 g_CommuSubSubStep;
u8 g_CommuExitFlag;
u8 g_CommuChoicePrimary;
u8 g_CommuChoiceSecondary;
u8 g_EmiStreamFlags;
MessageState g_UIMessageState;
volatile u8 g_FairyRoomTypeCounts[FAIRY_VILLAGE_VARIANT_COUNTER_COUNT];
u16 g_FairyFortuneMessages[FAIRY_VILLAGE_LABEL_ROW_COUNT][FAIRY_VILLAGE_LABEL_FIELD_COUNT];
const FairyGift g_FairyGifts[FAIRY_GIFT_COUNT] = {{0}};
const FairyRewardRoll g_FairyExploreRewardRolls[FAIRY_EXPLORE_TRIP_COUNT] = {{0}};
const char g_FairyRecordFormat[FAIRY_VILLAGE_FMT_SIZE] = "%d";

static int s_seq_stops;
static int s_xa_starts;
void SND_SeqStop(s32 group, s16 sequence) { (void)group; (void)sequence; s_seq_stops++; }
void SND_XAStartStream(s32 id, s32 mode) { (void)id; (void)mode; s_xa_starts++; }
u8 SND_XAIsIdle(void) { return 1; }
void SND_BGMPlay(s32 id, s32 level, s32 shape) { (void)id; (void)level; (void)shape; }
void UI_MessageStartArea(s32 id) { (void)id; }
void Script_DispatchSelector(u8 dir) { (void)dir; }

int main(void) {
    g_SaveData.snd_bgm_id = BGM_NONE;
    g_SaveData.scene_event.step = 0;
    Fairy_RunFarewellStream();
    assert(s_seq_stops == 0);
    assert(s_xa_starts == 1);
    assert(g_SaveData.scene_event.step == 1);
    return 0;
}
"""

_CASINO_BGM_NONE_UBSAN = """\
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "overlays/commu/commu02/08/fairy_casino.c"

static ScratchPad s_scratch;
uptr TestAddress(unsigned long address) {
    (void)address;
    return (uptr)&s_scratch;
}

SaveData g_SaveData;
GameAreaState g_GameArea;
Thread g_SysThreads[SYS_THREAD_COUNT];
const BGMTrack g_BGMTracks[BGM_TRACK_COUNT] = {{0x123, 0, 0}};
Commu02Scratch g_Commu02Scratch;
u8 g_Commu02SavedBGM;
u8 g_CommuSubStep;
u8 g_CommuStep;
u8 g_Commu02Selection;
s8 g_Commu02ChoiceCursor;
u8 g_AreaDrawFlags;
u8 g_TextVariables[16][0x20];
char g_CasinoFormatInt[CASINO_FMT_SHORT_LENGTH] = "%d";
u8 g_CasinoNumbersPrizes[CASINO_PRIZE_ENTRY_COUNT][CASINO_PRIZE_FIELD_COUNT];
u8 g_Fairies[FAIRY_ROSTER_COUNT][FAIRY_ROSTER_ENTRY_BYTES];
u8 g_DefaultMemberNames[PARTY_DEFAULT_MEMBER_COUNT][FAIRY_NAME_LENGTH];

static int s_seq_stops;
static int s_bgm_requests;
void SND_SeqStop(s32 group, s16 sequence) { (void)group; (void)sequence; s_seq_stops++; }
bool SND_BGMRequest(s32 bgm_id) { (void)bgm_id; s_bgm_requests++; return 0; }
void SND_BGMPlay(s32 id, s32 level, s32 shape) { (void)id; (void)level; (void)shape; }
s32 EMI_IsReady(void) { return 1; }
void SYS_ThreadWait(u16 ticks) { (void)ticks; }
void UI_ModeSet(u16 mode) { (void)mode; }
void UI_MessageStartArea(s32 id) { (void)id; }
u8* Item_GetRecord(s32 cat, s32 id) { (void)cat; (void)id; return g_TextVariables[2]; }

int main(void) {
    g_SaveData.snd_bgm_id = BGM_NONE;
    g_CommuSubStep = 0;
    FairyCasino_StartBGM();
    FairyCasino_NumbersStartBGM();
    g_SysThreads[2].state = 0;
    Fairy_StartWordPhraseBGM();
    Fairy_RestoreWordPhraseBGM();
    assert(s_seq_stops == 0);
    assert(s_bgm_requests == 4);
    return 0;
}
"""

_FISHING_DIV_UBSAN = """\
#include <assert.h>
#include <stdlib.h>
#include "overlays/area/area030/04/area030_04.c"

static ScratchPad s_scratch;
uptr TestAddress(unsigned long address) {
    (void)address;
    return (uptr)&s_scratch;
}

u8 g_FishingPullPatterns[FISHING_PULL_PATTERN_BYTES];
FishingSpecies g_FishingSpecies;

void Area_AddGridActor(void) {
    SELF(Actor)->screen_depth = -20;
}

int main(void) {
    Actor actor = {0};

    COORD_INT(actor.pos.z) = -10;
    SELF_SET(&actor);
    Fishing_ActorDrawScaled();
    assert(actor.scale.x == 0 && actor.scale.y == 0);

    assert(Fishing_GetPullOdds(0) == g_FishingPullPatterns);
    assert(Fishing_GetPullOdds(255) == g_FishingPullPatterns);
    assert(Fishing_GetPullOdds(1) == g_FishingSpecies.rows[0].pull_odds);
    return 0;
}
"""

_RESTORE_FORM_UBSAN = """\
#include <assert.h>
#include <stdlib.h>
#include "engine/gfx/palette/gfx_palette_load.c"
#include "overlays/battle/battle/03/battle_screen_effects.c"

static ScratchPad s_scratch;
static u8 s_palette_arena[0x8000];
static u8 s_palette_work[0x8000];
uptr TestAddress(unsigned long address) {
    if (address == SCRATCH_PAD) {
        return (uptr)&s_scratch;
    }
    if (address == PSX_ARENA_PALETTE_WORK) {
        return (uptr)s_palette_work;
    }
    return (uptr)s_palette_arena;
}

GameState g_Game;
SaveData g_SaveData;
BattleState g_Battle;
PartyMember* g_BattleEffectBattler;
PartyMember s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT];
BattleEffect g_BattleEffects[BATTLE_EFFECT_COUNT];
AreaEncounterPlacement g_AreaEncounterPlacement;
MenuPanelTask g_UIPanelTasks[MENU_PANEL_COUNT];
u8 g_GfxPalettePending;
u16 g_BattleSavedFormAP;
u16 g_BattleSavedFormStatus;
s32 g_BattleSavedFormDamageFlags;
u32 g_BattleSavedFormActionFlags;
u8 g_BattlePartyGaugePanelX[BATTLE_PARTY_GAUGE_PANEL_COUNT] = {0, 1, 2, 3};

s32 EMI_IsReady(void) { return 1; }
void GFX_PaletteFreeFadeTarget(void* target) { (void)target; }
u32 Battle_AllocEffect(BattleEffectMode mode, u32 kind) { (void)mode; (void)kind; return 0; }
s16 Area_HeightSample(s32 x, s32 y) { (void)x; (void)y; return 0; }
void Battle_RebuildPartyStats(void) {}
void Battle_RescaleStats(u8 slot) { (void)slot; }
void Script_Select(u8 idx) { (void)idx; }
void Battle_StartStatusFade(u32 status) { (void)status; }
void GFX_PaletteUploadRows(void) {}

typedef struct DummySpriteSection {
    CharacterSpritesSection header;
    u32 offsets[2];
    u16 colors[32];
} DummySpriteSection;

static void CheckGaugeSteps(void) {
    static const struct {
        u16 target, maximum;
        u8 ticks, width, extra, step, direction;
    } states[] = {
        /* Ordinary damage drains its tail, then recovery fills at the same speed. */
        {10, 55, 1, 10, 40, 2, 1},
        {10, 55, 20, 10, 0, 2, 0},
        {50, 55, 21, 50, 0, 2, 0},
        /* Accession interrupts a drain. Restore Form returns to half health. */
        {10, 55, 1, 10, 40, 2, 1},
        {42, 42, 1, 55, 0, 0, 0},
        {19, 42, 1, 24, 31, 1, 1},
        {10, 20, 1, 27, 0, 0, 0},
        {1, 5, 1, 11, 0, 0, 0},
        /* A nonempty pool keeps its last pixel. Zero capacity cancels a fill. */
        {1, 100, 1, 1, 0, 0, 0},
        {80, 100, 1, 1, 0, 2, 2},
        {0, 0, 1, 0, 0, 0, 0},
    };
    u8 width = 50, extra = 0, direction = 0;
    u16 last_max = 55, value = 50, step = 0;
    unsigned int i, tick;

    for (i = 0; i < ARRAY_COUNT(states); i++) {
        u16 target = states[i].target;
        u16 maximum = states[i].maximum;
        for (tick = 0; tick < states[i].ticks; tick++) {
            Battle_DispatchPanelTaskStep(&width, &maximum, &last_max, &value, &target, &extra, &step, &direction);
        }
        assert(value == states[i].target && target == value && last_max == states[i].maximum);
        assert(width == states[i].width && extra == states[i].extra);
        assert(step == states[i].step && direction == states[i].direction);
    }
}

int main(void) {
    DummySpriteSection sec = {0};
    PartyMember effect = {0};
    MenuPanelTask* panel = &g_UIPanelTasks[MENU_PANEL_BATTLER_FIRST];

    /* 1. GFX_PaletteLoad with NULL dest, NULL SELF, or NULL sprite_section must not SIGSEGV. */
    g_GfxPalettePending = 0;
    SELF_SET(NULL);
    GFX_PaletteLoad(s_palette_arena, 0);
    assert(g_GfxPalettePending == 0);
    SELF_SET(&g_Game.members[0]);
    ((Actor*)&g_Game.members[0])->sprite_section = NULL;
    GFX_PaletteLoad(s_palette_arena, 0);
    GFX_PaletteLoad(NULL, 0);
    assert(g_GfxPalettePending == 0);

    /* 2. Battle_RebuildFormBattler & Battle_StartFormRestore with all-zero s_BattleBattlerTemplates
     * (direct #217 Restore Form cast without prior Accession) must preserve sprite_section and not SIGSEGV. */
    sec.header.palette_offset = (u32)offsetof(DummySpriteSection, offsets);
    sec.offsets[0] = (u32)(offsetof(DummySpriteSection, colors) - offsetof(DummySpriteSection, offsets));
    g_Game.members[0].slot = 0;
    g_Game.members[0].facing = 1;
    g_Game.members[0].chr.character_id = CHAR_ID_WHELP;
    ((Actor*)&g_Game.members[0])->sprite_section = &sec;
    g_BattleEffectBattler = &g_Game.members[0];

    effect.header.mode = 3;
    SELF_SET(&effect);
    Battle_RebuildFormBattler();
    assert(((Actor*)&g_Game.members[0])->sprite_section == &sec);
    assert(g_GfxPalettePending == 1);
    assert(effect.header.mode == 4);

    g_GfxPalettePending = 0;
    effect.header.mode = 0;
    g_Game.members[0].chr.hp = 10;
    g_Game.members[0].chr.stats.max_hp = 20;
    g_Game.members[0].chr.ap = 999;
    g_Game.members[0].chr.stats.max_ap = 11;
    panel->flags = panel->ap_extra_bar = 5;
    panel->v.gauge.w = panel->v.gauge.h = 1;
    SELF_SET(&effect);
    Battle_StartFormRestore();
    assert(((Actor*)&g_Game.members[0])->sprite_section == &sec);
    assert(g_GfxPalettePending == 1);
    assert(effect.header.mode == 1);
    assert(panel->v.gauge.hp_bar == 27 && panel->v.gauge.ap_bar == 55);
    assert(!panel->flags && !panel->ap_extra_bar && !panel->v.gauge.w && !panel->v.gauge.h);
    assert(g_Game.members[0].chr.ap == 999);
    CheckGaugeSteps();
    return 0;
}
"""


def test_fairy_village_bgm_and_fishing_bounds(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    cases = [
        ("fairy-report-ubsan", _FAIRY_REPORT_UBSAN),
        ("sound-bgm-ubsan", _SOUND_BGM_UBSAN),
        ("fairy-bgm-none-ubsan", _FAIRY_BGM_NONE_UBSAN),
        ("casino-bgm-none-ubsan", _CASINO_BGM_NONE_UBSAN),
        ("fishing-div-ubsan", _FISHING_DIV_UBSAN),
    ]
    for name, source in cases:
        run = _build_and_run_bounds(
            tmp_path,
            name,
            source,
            [],
            host_psyq_headers,
            extra_flags=[
                "-no-pie",
                "-fsanitize=address,undefined",
                "-fno-sanitize-recover=all",
                "-Wl,--unresolved-symbols=ignore-in-object-files",
            ],
        )
        assert run.returncode == 0, f"{name}: {run.stdout}{run.stderr}"
