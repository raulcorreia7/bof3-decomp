/* area198: one source file; the bytes show no boundary inside this image. */
#include "area198_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(198);

static void Area_MyriaFightFadePalette(s32 scale);

/* area198's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static s32 Area_MyriaFightFadeUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaFightFadeStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C48 */
MATCH void Area_MyriaFightFadeStart(void) {
    Area_MyriaFightFadePalette(0);
    SELF(Actor)->header.step += 1;
}

/* func_801F2C80 */
MATCH static void Area_MyriaFightFadeWait(void) {
    volatile u8* work;
    u8           flag;

    flag = g_ScriptVars[0];
    if (flag == 0xDu) {
        work    = SELF(u8);
        work[2] = (work[2] + 1u);
    }
}

/* func_801F2CB8 */
MATCH static void Area_MyriaFightFadeIn(void) {
    SELF(Actor)->timer += 1;
    Area_MyriaFightFadePalette(SELF(Actor)->timer);
    if (SELF(Actor)->timer >= 128) {
        Actor_Clear();
    }
}

/* func_801F2D28 */
MATCH static void Area_MyriaFightFadePalette(s32 scale) {
    s32        block;
    u16*       destination;
    const u16* source;
    u16*       out;
    const u16* in;
    u16*       limit;
    u32        color;
    u32        packed;
    s32        green;
    s32        blue;

    /* The two palette blocks this pass scales: destination then source. */
    block       = 0;
    destination = MEM_PTR(u16, AREA_PALETTE_WORK + 0x800u);
    source      = MEM_PTR(const u16, AREA_PALETTE_ARENA + 0x800u);
    do {
        out   = destination;
        in    = source;
        limit = destination + 0x100;
        do {
            color  = *in;
            packed = ((s32)(color & 0x1F) * scale) / 0x80;
            green  = ((s32)((color & HALF_MASK) >> 5 & 0x1F) * scale) / 0x80;
            blue   = ((s32)((color & HALF_MASK) >> 10 & 0x1F) * scale) / 0x80;
            packed |= (blue << 10) | (green << 5);
            if (packed == 0 && (color & HALF_MASK) != 0) {
                packed = 0x8000;
            }
            *out++ = (u16)packed;
            in++;
        } while ((s32)out < (s32)limit);
        destination += 0x100;
        block++;
        source += 0x100;
    } while (block < 2);
    g_GfxPalettePending = 1;
}

/* func_801F2E04 */
MATCH static void Area_StartPaletteAnimation(void) {
    GFX_PaletteFreeSlotOwner(g_Self);
    GFX_PaletteStartAnimation(SELF(u8), (u8*)D_801F4324);
    SELF(Actor)->mirror = 1;
    Script_Select(0);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_BeginAreaScript.inc.c"

#include "overlays/area/shared/Area_ActorFreePalette.inc.c"

MATCH static void func_801F2FFC(void) {
    Actor* work;
    u8     count;
    s8     tint_a;
    s8     tint_b;
    s8     tint_c;

    work = SELF(Actor);
    COORD_INT(work->pos.z) -= 0x10;
    count = g_ScriptState->count;
    if (count < 0x80 && (count & 3) == 0) {
        Script_Begin(D_801F43AC[(count >> 2) & 3], (u16)(work->script_pc - 2));
    }
    g_ScriptState->count++;
    work = SELF(Actor);
    if (COORD_INT(work->pos.z) < -0x280) {
        tint_a = work->tint.steps.delta.r;
        if (tint_a >= -0x7F) {
            work->tint.steps.delta.r = tint_a - 1;
            work                     = SELF(Actor);
        }
        tint_b = work->tint.steps.delta.g;
        if (tint_b >= -0x7F) {
            work->tint.steps.delta.g = tint_b - 1;
        }
        work   = SELF(Actor);
        tint_c = work->tint.steps.delta.b;
        if (tint_c >= -0x7F) {
            work->tint.steps.delta.b = tint_c - 1;
        }
    }
    if (COORD_INT(SELF(Actor)->pos.z) == -0xA00) {
        g_ScriptVars[0]++;
    }
    if (COORD_INT(SELF(Actor)->pos.z) >= -0xC7F) {
        g_ScriptState->cursor -= 2;
    } else {
        g_ScriptState->count = 0;
    }
}

MATCH static void func_801F319C(void) {
    s32 slot;

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0xA6;
        g_SpawnedActors[slot].unk_06       = 1;
        g_SpawnedActors[slot].unk_07       = g_CurrentActor - g_Actors;
    }
    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0xA6;
        g_SpawnedActors[slot].unk_06       = 0;
        g_SpawnedActors[slot].unk_07       = g_CurrentActor - g_Actors;
    }
    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0xA6;
        g_SpawnedActors[slot].unk_06       = 2;
        g_SpawnedActors[slot].unk_07       = g_CurrentActor - g_Actors;
    }
}

MATCH static void func_801F3388(void) {
    Actor* work;
    Actor* task;

    work = SELF(Actor);
    work->pos.x.fixed += D_801F43B0[work->counter & 0xF] << 11;
    work->pos.y.fixed -= D_801F43B0[work->counter & 0xF] << 11;
    COORD_INT(work->pos.z) += D_801F43B0[work->counter & 0xF] * 16;
    work->counter -= 1;
    g_ScriptState->cursor -= 2;

    if (g_ScriptVars[1] != 0) {
        s32 index;

        index = Actor_FindFreeSpawned() & BYTE_MASK;
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[index].type         = 0xAC;
        }
        g_ScriptVars[1]          = 0;
        task                     = SELF(Actor);
        task->tint.steps.delta.b = -0x40;
        task->tint.steps.delta.g = -0x40;
        task->tint.steps.delta.r = -0x40;
    } else {
        if (SELF(Actor)->tint.steps.delta.r != 0) {
            SELF(Actor)->tint.steps.delta.r += 8;
        }
        if (SELF(Actor)->tint.steps.delta.g != 0) {
            SELF(Actor)->tint.steps.delta.g += 8;
        }
        if (SELF(Actor)->tint.steps.delta.b != 0) {
            SELF(Actor)->tint.steps.delta.b += 8;
        }
    }
}

MATCH static void func_801F3528(void) {
    s32 diff;

    diff = (TO_COORD(25) - SELF(Actor)->pos.x.fixed) >> 15;
    if (diff != 0) {
        g_ScriptState->steps   = abs(diff);
        SELF(Actor)->direction = FACING_RIGHT;
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_PaletteFreeOnChange.inc.c"

static void func_801F36B4(void);
static void func_801F3B98(void);

MATCH static void func_801F3600(void) {
    /* FAKE: the best unpinned form differs in two instructions; retail reserves eight more frame bytes. */
    FAKE_STACK_PADS(u8, 8);

    if ((g_FrameCount & 7) == 0) {
        if (g_ScriptVars[0] >= 3) {
            /* FAKE: the best unpinned form differs in two instructions; retail loads the task byte into v1. */
            FAKE_REG(u8, task_step, "v1")    = SELF(Actor)->param.value;
            /* FAKE: the best unpinned form differs in two instructions; retail masks the byte into v0. */
            FAKE_REG(s32, masked_step, "v0") = task_step & 7;
            if (masked_step == 0) {
                /* FAKE: the best unpinned form differs in two instructions; retail passes zero in a0. */
                FAKE_REG(s32, sound_arg, "a0") = 0;
                SND_SEPlay(sound_arg);
            }
            func_801F36B4();
            if (g_ScriptVars[0] >= 4) {
                func_801F36B4();
            }
        }
    }
    g_ScriptState->cursor -= 2;
}

MATCH static void func_801F36B4(void) {
    Actor* work;
    s16    slot;
    u8     x;
    u8     y;

    work = SELF(Actor);
    slot = g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
    if (slot != GAME_NONE) {
        Actor_SpawnFromRecord(D_801F43C0);
        SELF(Actor)->vel.z            = 8;
        SELF(Actor)->vel.y            = 0;
        SELF(Actor)->vel.x            = 0;
        SELF(Actor)->timer            = 0x10;
        COORD_INT(SELF(Actor)->pos.z) = (RANDOM_MOD(30) - 6) << 5;
        SELF(Actor)->rotation         = 1;
        do {
            x = RANDOM_MOD(14) + 0x10;
            y = RANDOM_MOD(25) + 0xB;
        } while (x - 0x15 < 5 && y - 0x10 < 5);
        SELF(Actor)->pos.x.fixed = TO_COORD(x);
        SELF(Actor)->pos.y.fixed = TO_COORD(y);
    }
    SELF_SET(work);
    work->param.value += 1;
}

MATCH static void func_801F3854(void) {
    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    if (SELF(Actor)->param.actor_slot != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 0xA7;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.y.fixed  = SELF(Actor)->pos.y.fixed;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.z.fixed  = SELF(Actor)->pos.z.fixed + TO_COORD(256);
        return;
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F39B4 */
MATCH static void Area_StartPaletteAnimation_801F39B4(void) {
    GFX_PaletteFreeSlotOwner(g_Self);
    GFX_PaletteStartAnimation(SELF(u8), D_801F4368);
    SELF(Actor)->mirror = 1;
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    Script_Select(0);
}

/* func_801F3A24 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunMode.inc.c"

MATCH static void func_801F3A68(void) {
    SELF(Actor)->pos.x.fixed = g_Actors[SELF(Actor)->option_flags].pos.x.fixed;
    SELF(Actor)->pos.y.fixed = g_Actors[SELF(Actor)->option_flags].pos.y.fixed;
    SELF(Actor)->pos.z.fixed = g_Actors[SELF(Actor)->option_flags].pos.z.fixed;
    Area_SceneSelectRecord(D_801F43D8[SELF(Actor)->vars[3]].scene_record);
    SELF(Actor)->scale_flag   = 1;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    Script_Select(D_801F43D8[SELF(Actor)->vars[3]].script);
    SELF(Actor)->header.mode = 1;
    func_801F3B98();
}

MATCH static void func_801F3B98(void) {
    Actor* actor;

    actor                     = &g_Actors[SELF(Actor)->option_flags];
    SELF(Actor)->header.flags = actor->header.flags;
    Script_AnimStepLoop();
    Area_AddActor();
    SELF(Actor)->tint.bytes.flags = actor->tint.bytes.flags;
    SELF(Actor)->tint.bytes.rgb.r = actor->tint.bytes.rgb.r;
    SELF(Actor)->tint.bytes.rgb.g = actor->tint.bytes.rgb.g;
    SELF(Actor)->tint.bytes.rgb.b = actor->tint.bytes.rgb.b;
    SELF(Actor)->clut_select      = actor->clut_select;
    SELF(Actor)->scale_flag       = actor->scale_flag;
    SELF(Actor)->scale.x          = actor->scale.x;
    SELF(Actor)->scale.y          = actor->scale.y;
    SELF(Actor)->screen_x         = actor->screen_x;
    SELF(Actor)->screen_y         = actor->screen_y;
    SELF(Actor)->sort_key         = actor->sort_key;
    SELF(Actor)->unk_60           = actor->unk_60;
    SELF(Actor)->draw_layer       = 6;
    if (SELF(Actor)->scale_flag != 0) {
        SELF(Actor)->screen_x += Area_RoundSpriteCoordinate_801F3DCC(D_801F43D4[SELF(Actor)->vars[3]].x * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
        SELF(Actor)->screen_y += Area_RoundSpriteCoordinate_801F3DCC(D_801F43D4[SELF(Actor)->vars[3]].y * SELF(Actor)->scale.y, SELF(Actor)->scale.y);
    } else {
        SELF(Actor)->screen_x += Area_RoundSpriteCoordinate_801F3DCC(TO_COORD(D_801F43D4[SELF(Actor)->vars[3]].x), TO_COORD(1));
        SELF(Actor)->screen_y += Area_RoundSpriteCoordinate_801F3DCC(TO_COORD(D_801F43D4[SELF(Actor)->vars[3]].y), TO_COORD(1));
    }
}

#include "shared/Area_RoundSpriteCoordinate.inc.c"
