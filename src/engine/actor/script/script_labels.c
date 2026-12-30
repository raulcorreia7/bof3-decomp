#include "engine/game/00/game_00.h"

/* The script label search. */

/* func_801AC8F0 */
/* Seeks the label record the cursor refers to and returns its offset. */
/* func_801AC8F0 */
MATCH u16 Script_FindLabel(ScriptState* state, u8 wanted_id, ScriptStream base) {
    s32          offset = 0;
    u16          cursor;
    ScriptStream record;
    s32          opcode;
    PORT(u32 port_steps__ = 0;)

    ReturnValueIfNull(base, 0);
    cursor = state->cursor;
    if (!(cursor & ACTOR_SCRIPT_LABEL_FLAG)) {
        return cursor;
    }
    PORT(if (base == NULL) return 0;)
    if (base[offset] == ACTOR_SCRIPT_FLOW_SKIP && base[offset + 1] == wanted_id) {
        goto done;
    }
loop:
    PORT(if (++port_steps__ > 0x10000u) return 0;)
    record = base + (u16)offset;
    opcode = record[0];
    if ((opcode & BYTE_MASK) == ACTOR_SCRIPT_MOTION_SET_ACTOR_MODE) {
        if (record[1] == ACTOR_MODE_ATTACH) {
            offset += 5;
        } else {
            offset += 2;
        }
    } else if ((opcode - ACTOR_SCRIPT_FLOW_RUN_SCRIPT) < 2U) {
        if (record[3] & ACTOR_SCRIPT_RUN_BEGIN) {
            offset += 5;
        } else {
            offset += 4;
        }
    } else {
        PORT(if (s_ActorScriptLengths[opcode & BYTE_MASK] == 0) return 0;)
        offset += s_ActorScriptLengths[opcode & BYTE_MASK];
    }
    ReturnValueIfOob(offset, HALF_MASK, 0);
    if (base[(u16)offset] != ACTOR_SCRIPT_FLOW_SKIP || base[(u16)offset + 1] != wanted_id) {
        goto loop;
    }
done:
    return offset;
}

/* Merged from script_tint.c */
/* The palette fades that actor script stages 0x87 and 0x88 run. */

/* func_801AC9D0 */
MATCH void Script_TintLightenDispatch(void) {
    Callback handler;
    ReturnIfOob(SELF(Actor)->vars[1], SCRIPT_TINT_STEP_COUNT);
    handler = g_ScriptTintLightenStepHandlers[SELF(Actor)->vars[1]];
    handler();
}

/* func_801ACA14 */
MATCH void Script_TintLightenStart(void) {
    Actor* flags_set;
    Actor* tint;
    Actor* actor;

    g_CurrentActor->fade_slot = GFX_PaletteAllocFade(SELF(Actor), 0U, 0U, 0U, 1);
    flags_set                 = SELF(Actor);
    flags_set->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    tint                          = SELF(Actor);
    tint->tint.delta.b            = -0x40;
    tint->tint.delta.g            = -0x40;
    tint->tint.delta.r            = -0x40;
    SELF(Actor)->tint.delta.flags = 1;
    actor                         = SELF(Actor);
    g_CurrentActor->script_cursor = (g_CurrentActor->script_cursor - 1);
    actor->vars[1]                = 1;
}

/* func_801ACAC0 */
MATCH void Script_TintLightenStep(void) {
    Actor* work_5D;
    Actor* work_5E;
    Actor* work_flags;
    s8     tint_5D;
    s8     tint_5E;
    s8     tint_5F;

    work_5D = SELF(Actor);
    tint_5D = work_5D->tint.delta.r;
    if (tint_5D != -0x80) {
        work_5D->tint.delta.r = (tint_5D - 4);
    }
    work_5E = SELF(Actor);
    tint_5E = work_5E->tint.delta.g;
    if (tint_5E != -0x80) {
        work_5E->tint.delta.g = (tint_5E - 4);
    }
    tint_5F = SELF(Actor)->tint.delta.b;
    if (tint_5F != -0x80) {
        SELF(Actor)->tint.delta.b = (tint_5F - 4);
    }
    if ((SELF(Actor)->tint.raw & ~0xFF) == 0x80808000) {
        GFX_PaletteFreeFade(g_CurrentActor->fade_slot);
        work_flags               = SELF(Actor);
        work_flags->header.flags = (work_flags->header.flags | ACTOR_FLAG_HIDDEN);
        SELF(Actor)->vars[1]     = 0;
        return;
    }
    g_CurrentActor->script_cursor = (g_CurrentActor->script_cursor - 1);
}

/* func_801ACBC4 */
MATCH void Script_TintDarkenDispatch(void) {
    Callback handler;
    ReturnIfOob(SELF(Actor)->vars[1], SCRIPT_TINT_STEP_COUNT);
    handler = g_ScriptTintDarkenStepHandlers[SELF(Actor)->vars[1]];
    handler();
}

/* func_801ACC08 */
MATCH void Script_TintDarkenStart(void) {
    Actor* flags_set;
    Actor* flags_clear;
    Actor* tint;

    g_CurrentActor->fade_slot = GFX_PaletteAllocFade(SELF(Actor), 0U, 0U, 0U, 1);
    flags_set                 = SELF(Actor);
    flags_set->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    flags_clear = SELF(Actor);
    flags_clear->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->tint.delta.flags = 1;
    tint                          = SELF(Actor);
    tint->tint.delta.b            = -0x80;
    tint->tint.delta.g            = -0x80;
    tint->tint.delta.r            = -0x80;
    SELF(Actor)->vars[1]          = 1;
    g_CurrentActor->script_cursor = (g_CurrentActor->script_cursor - 1);
}

/* func_801ACCD8 */
MATCH void Script_TintDarkenStep(void) {
    s8     tune_a;
    s8     tune_b;
    s8     tune_c;
    Actor* spad;
    Actor* spad2;
    Actor* spad3;
    Actor* spad4;

    spad   = SELF(Actor);
    tune_a = spad->tint.delta.r;
    if (tune_a < -0x40) {
        spad->tint.delta.r = (tune_a + 4);
    }
    spad2  = SELF(Actor);
    tune_b = spad2->tint.delta.g;
    if (tune_b < -0x40) {
        spad2->tint.delta.g = (tune_b + 4);
    }
    tune_c = SELF(Actor)->tint.delta.b;
    if (tune_c < -0x40) {
        SELF(Actor)->tint.delta.b = (tune_c + 4);
    }
    if ((SELF(Actor)->tint.raw & ~0xFF) == 0xC0C0C000) {
        GFX_PaletteFreeFade(g_CurrentActor->fade_slot);
        spad3                       = SELF(Actor);
        spad3->header.flags         = (spad3->header.flags & ~ACTOR_FLAG_SEMI_TRANSPARENT);
        SELF(Actor)->tint.rgb.flags = 0;
        spad4                       = SELF(Actor);
        spad4->tint.delta.b         = 0;
        spad4->tint.delta.g         = 0;
        spad4->tint.delta.r         = 0;
        SELF(Actor)->vars[1]        = 0;
        return;
    }
    g_CurrentActor->script_cursor = (g_CurrentActor->script_cursor - 1);
}
