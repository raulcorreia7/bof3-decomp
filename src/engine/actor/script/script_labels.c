/* The script label search and the palette fades its actors run. */
#include "engine/game/00/game_00.h"

/* func_801AC8F0 */
/* Seeks the label record the cursor refers to and returns its offset. */
MATCH u16 Script_FindLabel(ScriptState* state, u8 wanted_id, ScriptStream base) {
    s32          offset = 0;
    u16          cursor;
    ScriptStream record;
    s32          opcode;

    cursor = state->cursor;
    if (!(cursor & ACTOR_SCRIPT_LABEL_FLAG)) {
        return cursor;
    }
    if (base[offset] == ACTOR_SCRIPT_FLOW_SKIP && base[offset + 1] == wanted_id) {
        goto done;
    }
loop:
    record = base + (u16)offset;
    opcode = record[0];
    if ((opcode & BYTE_MASK) == ACTOR_SCRIPT_MOTION_SET_ACTOR_MODE) {
        if (record[1] == 7) {
            offset += 5;
        } else {
            offset += 2;
        }
    } else if ((opcode - ACTOR_SCRIPT_FLOW_RUN_SCRIPT) < 2U) {
        if (record[3] & 0x2) {
            offset += 5;
        } else {
            offset += 4;
        }
    } else {
        offset += s_ActorScriptLengths[opcode & BYTE_MASK];
    }
    if (base[(u16)offset] != ACTOR_SCRIPT_FLOW_SKIP || base[(u16)offset + 1] != wanted_id) {
        goto loop;
    }
done:
    return offset;
}

MATCH void func_801AC9D0(void) {
    Callback handler = D_801C88FC[SELF(Actor)->unk_04];
    handler();
}

MATCH void func_801ACA14(void) {
    Actor* flags_set;
    Actor* tint;
    Actor* work;

    g_CurrentActor->unk_93 = GFX_PaletteAllocFade(SELF(Actor), 0U, 0U, 0U, 1);
    flags_set              = SELF(Actor);
    flags_set->header.flags |= 0x20;
    tint                          = SELF(Actor);
    tint->tint.steps.delta.b      = -0x40;
    tint->tint.steps.delta.g      = -0x40;
    tint->tint.steps.delta.r      = -0x40;
    SELF(Actor)->tint.steps.flags = 1;
    work                          = SELF(Actor);
    g_CurrentActor->unk_7E        = (g_CurrentActor->unk_7E - 1);
    work->unk_04                  = 1;
}

MATCH void func_801ACAC0(void) {
    Actor* work_5D;
    Actor* work_5E;
    Actor* work_flags;
    s8     tint_5D;
    s8     tint_5E;
    s8     tint_5F;

    work_5D = SELF(Actor);
    tint_5D = work_5D->tint.steps.delta.r;
    if (tint_5D != -0x80) {
        work_5D->tint.steps.delta.r = (tint_5D - 4);
    }
    work_5E = SELF(Actor);
    tint_5E = work_5E->tint.steps.delta.g;
    if (tint_5E != -0x80) {
        work_5E->tint.steps.delta.g = (tint_5E - 4);
    }
    tint_5F = SELF(Actor)->tint.steps.delta.b;
    if (tint_5F != -0x80) {
        SELF(Actor)->tint.steps.delta.b = (tint_5F - 4);
    }
    if ((SELF(Actor)->tint.raw & ~0xFF) == 0x80808000) {
        GFX_PaletteFreeFade(g_CurrentActor->unk_93);
        work_flags               = SELF(Actor);
        work_flags->header.flags = (work_flags->header.flags | 0x40);
        SELF(Actor)->unk_04      = 0;
        return;
    }
    g_CurrentActor->unk_7E = (g_CurrentActor->unk_7E - 1);
}

MATCH void func_801ACBC4(void) {
    Callback handler = D_801C8904[SELF(Actor)->unk_04];
    handler();
}

MATCH void func_801ACC08(void) {
    Actor* flags_set;
    Actor* flags_clear;
    Actor* tint;

    g_CurrentActor->unk_93 = GFX_PaletteAllocFade(SELF(Actor), 0U, 0U, 0U, 1);
    flags_set              = SELF(Actor);
    flags_set->header.flags |= 0x20;
    flags_clear = SELF(Actor);
    flags_clear->header.flags &= 0xBF;
    SELF(Actor)->tint.steps.flags = 1;
    tint                          = SELF(Actor);
    tint->tint.steps.delta.b      = -0x80;
    tint->tint.steps.delta.g      = -0x80;
    tint->tint.steps.delta.r      = -0x80;
    SELF(Actor)->unk_04           = 1;
    g_CurrentActor->unk_7E        = (g_CurrentActor->unk_7E - 1);
}

MATCH void func_801ACCD8(void) {
    s8     tuneA;
    s8     tuneB;
    s8     tuneC;
    Actor* spad;
    Actor* spad2;
    Actor* spad3;
    Actor* spad4;

    spad  = SELF(Actor);
    tuneA = spad->tint.steps.delta.r;
    if (tuneA < -0x40) {
        spad->tint.steps.delta.r = (tuneA + 4);
    }
    spad2 = SELF(Actor);
    tuneB = spad2->tint.steps.delta.g;
    if (tuneB < -0x40) {
        spad2->tint.steps.delta.g = (tuneB + 4);
    }
    tuneC = SELF(Actor)->tint.steps.delta.b;
    if (tuneC < -0x40) {
        SELF(Actor)->tint.steps.delta.b = (tuneC + 4);
    }
    if ((SELF(Actor)->tint.raw & ~0xFF) == 0xC0C0C000) {
        GFX_PaletteFreeFade(g_CurrentActor->unk_93);
        spad3                         = SELF(Actor);
        spad3->header.flags           = (spad3->header.flags & 0xDF);
        SELF(Actor)->tint.bytes.flags = 0;
        spad4                         = SELF(Actor);
        spad4->tint.steps.delta.b     = 0;
        spad4->tint.steps.delta.g     = 0;
        spad4->tint.steps.delta.r     = 0;
        SELF(Actor)->unk_04           = 0;
        return;
    }
    g_CurrentActor->unk_7E = (g_CurrentActor->unk_7E - 1);
}
