/* area174: code that recurs in other area overlays. */
#include "area174_13.h"

/* func_801F3C8C */
MATCH static void Area_StartPaletteAnimation(void) {
    GFX_PaletteFreeSlotOwner(g_Self);
    GFX_PaletteStartAnimation(SELF(u8), (u8*)D_801F66D4);
    SELF(Actor)->mirror = 1;
    Script_Select(9);
}

/* Frees the area palette when the area changes. */
/* func_801F3CE4 */
MATCH static void Area_PaletteFreeOnChange(void) {
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        GFX_PaletteFreeSlotOwner(g_Self);
    } else {
        FIELD(u16, (void*)(u32)g_ScriptState, 0xAu) = (FIELD(u16, (void*)(u32)g_ScriptState, 0xAu) - 2u);
    }
}

/* func_801F3D40 */
MATCH static void Area_MyriaRoomWaitWhileAreaChange(void) {
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        g_ScriptState->cursor = (g_ScriptState->cursor - 2u);
    }
}

/* func_801F3D78 */
MATCH static void Area_MyriaRoomSpawnEffect9DVariant0(void) {
    u8  actor_slot;
    s32 link;

    actor_slot = Actor_FindFreeSpawned();
    if (actor_slot != GAME_NONE) {
        g_SpawnedActors[actor_slot].header.flags = 1;
        g_SpawnedActors[actor_slot].type         = 0x9D;
        g_SpawnedActors[actor_slot].unk_06       = 0;
        g_SpawnedActors[actor_slot].screen_y     = 0xA5;
        link                                     = (s32)(-(((s32)g_CurrentActor - (s32)g_Actors) * ACTOR_LINK_MULTIPLIER)) >> 3;
        g_SpawnedActors[actor_slot].link         = link;
        g_SpawnedActors[actor_slot].screen_x     = (link & BYTE_MASK) * 24 + 12;
    }
    SELF(Actor)->param.actor_slot = actor_slot;
}

/* func_801F3E68 */
MATCH static void Area_MyriaRoomSpawnEffect9DVariant1(void) {
    u8  actor_slot;
    s32 link;

    actor_slot = Actor_FindFreeSpawned();
    if (actor_slot != GAME_NONE) {
        g_SpawnedActors[actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_slot].type         = 0x9D;
        g_SpawnedActors[actor_slot].unk_06       = 1;
        g_SpawnedActors[actor_slot].screen_y     = 0xA5;
        link                                     = (s32)(-(((s32)g_CurrentActor - (s32)g_Actors) * ACTOR_LINK_MULTIPLIER)) >> 3;
        g_SpawnedActors[actor_slot].link         = link;
        g_SpawnedActors[actor_slot].screen_x     = (link & BYTE_MASK) * 24 + 12;
    }
}

MATCH static void func_801F3F4C(void) {
    g_SpawnedActors[SELF(Actor)->param.actor_slot].header.mode  = 3;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].pad_4B[0x12] = 0x70;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].pad_4B[0x13] = 0x30;
}

MATCH static void func_801F3FFC(void) {
    s8     tint_a;
    s8     tint_b;
    s8     tint_c;
    Actor* work;
    Actor* scratch;

    work = SELF(Actor);
    COORD_INT(work->pos.z) -= 0x14;
    tint_a = work->tint.steps.delta.r;
    if (tint_a < -0x40) {
        work->tint.steps.delta.r = tint_a + 2;
    }
    scratch = SELF(Actor);
    tint_b  = scratch->tint.steps.delta.g;
    if (tint_b < -0x40) {
        scratch->tint.steps.delta.g = tint_b + 2;
        scratch                     = SELF(Actor);
    }
    tint_c = scratch->tint.steps.delta.b;
    if (tint_c < -0x40) {
        scratch->tint.steps.delta.b = tint_c + 2;
    }
    if (COORD_INT(SELF(Actor)->pos.z) == 0xA00) {
        SELF(Actor)->header.flags &= ~0x20;
        SELF(Actor)->tint.bytes.flags = 0;
        {
            Actor* task            = SELF(Actor);
            task->tint.bytes.rgb.b = 0;
            task->tint.bytes.rgb.g = 0;
            task->tint.bytes.rgb.r = 0;
        }
    } else {
        g_CurrentActor->unk_7E -= 2;
    }
}

#include "overlays/area/shared/Actor_BeginScriptFromAreaTable.h"

#include "overlays/area/shared/Actor_BeginScriptFromAreaTableAtStart.h"

/* func_801F4278 */
MATCH static void Area_MyriaRoomSpawnAheadActor0(void) {
    AREA_SPAWN_AHEAD_ACTOR(0);
}

/* func_801F43FC */
MATCH static void Area_MyriaRoomSpawnLinkedActorA1(void) {
    AREA_SPAWN_LINKED_ACTOR(0xA1);
}

MATCH static void func_801F4594(void) {
    Actor* work;
    Actor* other;
    u8*    record;

    record = (u8*)(g_GameState->u.field.index);
    record += g_ScriptState->cursor;
    if (g_ScriptVars[0] < record[2]) {
        work = SELF(Actor);
        work->pos.x.fixed += D_801F6754[work->unk_0A & 0xF] << 11;
        work->pos.y.fixed -= D_801F6754[work->unk_0A & 0xF] << 11;
        work->unk_0A--;
        g_GameState->u.field.unk_122 -= 2;
    } else {
        other = SELF(Actor);
        other->pos.x.fixed &= ~0x7FFF;
        other->pos.y.fixed &= ~0x7FFF;
        g_ScriptState->cursor++;
    }
}

/* func_801F4688 */
MATCH static void Area_MyriaRoomSpawnAheadActor2(void) {
    AREA_SPAWN_AHEAD_ACTOR(2);
}

#include "overlays/area/shared/Actor_RunScriptRowStep.h"

/* func_801F4810 */
MATCH static void Area_MyriaRoomTurnRightStep(void) {
    u8* bank;
    u8* table;
    u8* row;

    ACTOR_RUN_SCRIPT_ROW_STEP(SELF(Actor)->direction + 1);
}

#include "overlays/area/shared/Actor_RunScriptRowStep.h"

static void Area_MyriaRoomSetPose(u8* pairs, s32 facing);
static void Area_MyriaRoomFadeTintUp(void);
static void func_801F4C68(void);

/* func_801F48EC */
MATCH static void Area_MyriaRoomTurnLeftStep(void) {
    u8* bank;
    u8* table;
    u8* row;

    ACTOR_RUN_SCRIPT_ROW_STEP(SELF(Actor)->direction - 1);
}

MATCH static void func_801F49C8(void) {
    u8* bank;
    u8* table;
    u8* row;
    u8  step;

    bank  = g_AreaLoads[g_GameAreaId];
    table = FIELD(u8*, bank, 0x10);
    row   = FIELD(u8*, table, g_ScriptState->script_index * 4);
    row += g_ScriptState->cursor;
    step = row[2];
    Area_MyriaRoomSetPose(D_801F6748[step], g_Game.members[0].facing ^ 0x4);
    g_ScriptState->cursor++;
}

/* func_801F4A5C */
MATCH static void Area_MyriaRoomSetPose(u8* pairs, s32 facing) {
    u8 offset;

    offset                 = facing * 2;
    SELF(Actor)->direction = facing;
    Script_Select(pairs[offset]);
    SELF(Actor)->mirror = pairs[offset + 1];
}

/* func_801F4AB4 */
MATCH static void Area_MyriaRoomRunFade(void) {
    Callback table[2] = {Area_MyriaRoomFadeTintUp, func_801F4C68};

    table[SELF(Actor)->work[1]]();
}

/* func_801F4B0C */
MATCH static void Area_MyriaRoomFadeTintUp(void) {
    Actor* work;

    COORD_INT(SELF(Actor)->pos.z) += 8;
    if (g_PaletteFades[g_CurrentActor->unk_93].offset.r < 30) {
        g_PaletteFades[g_CurrentActor->unk_93].offset.r += 2;
        g_PaletteFades[g_CurrentActor->unk_93].offset.g += 2;
        g_PaletteFades[g_CurrentActor->unk_93].offset.b += 2;
    } else {
        SELF(Actor)->header.flags |= 0x20;
        SELF(Actor)->tint.bytes.flags = 1;
        work                          = SELF(Actor);
        work->tint.steps.delta.r = work->tint.steps.delta.g = work->tint.steps.delta.b = -0x40;
        SELF(Actor)->work[1]                                                           = 1;
    }
    g_ScriptState->cursor -= 2;
}

MATCH static void func_801F4C68(void) {
    Actor* work;
    s8     shade;

    work = SELF(Actor);
    COORD_INT(work->pos.z) += 8;
    shade = work->tint.steps.delta.r;
    if (shade != -0x80) {
        work->tint.steps.delta.r = shade - 4;
        SELF(Actor)->tint.bytes.rgb.g -= 4;
        SELF(Actor)->tint.bytes.rgb.b -= 4;
        g_ScriptState->cursor -= 2;
    } else {
        work->header.flags |= 0x40;
        SELF(Actor)->work[1] = 0;
    }
}

/* func_801F4D1C */
MATCH static void Area_PaletteFreeOnAreaChange(void) {
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        GFX_PaletteFreeSlotOwner(g_Self);
    }
}

MATCH static void func_801F4D54(void) {
    GFX_PaletteLoad((SELF(Actor)->work[2] << 6) + GAME_PALETTE_STAGE, 1);
}

/* func_801F4D90 */
MATCH static void Area_MyriaRoomSpawnLinkedActorA3(void) {
    AREA_SPAWN_LINKED_ACTOR(0xA3);
}

/* func_801F4F28 */
MATCH static void Scene_WaitEmi(void) {
    if (!EMI_IsReady()) {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F4F6C */
MATCH static void Area_AnswerPickStep(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScenarioState.step = 0x1E;
    } else {
        g_ScenarioState.step = 0xA;
    }
}

/* func_801F4F9C */
MATCH static void Area_DoNothing(void) {
}

MATCH s32 func_801F4FA4(void) {
    return 0;
}
