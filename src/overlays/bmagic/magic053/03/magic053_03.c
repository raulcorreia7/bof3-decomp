/* magic053: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic053_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801EEC10 */
MATCH void BMagic_LavaburstTask(void) {
    StepRoutines3 handlers = g_BMagicLavaburstStepRoutines;
    PartyMember*  saved_task;
    PartyMember*  saved_battler;
    u8            i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(D_801F0578, BMagic_DispatchEffectModeAt6);
}

/* func_801EED18 */
MATCH void BMagic_LavaburstStart(void) {
    PartyMember* owner;
    s32          i;
    u8           slot;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    Battle_ProjectRange();
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        if (!BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
        }
    } else {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
        }
    }
    SELF(PartyMember)->param.unk_0B = 0;
    SELF(PartyMember)->unk_09       = 16;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 8; i++) {
        slot                               = Battle_AllocEffect(1, 94);
        owner                              = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].target.party = owner;
        g_BattleEffects[slot].unk_04       = D_801F0548[i] >> 4;
        g_BattleEffects[slot].unk_0B       = i;
        g_BattleEffects[slot].arg.unk_09   = D_801F0548[i] + 1;
        SELF(PartyMember)->param.unk_0B += 1;
    }
    for (i = 0; i < AREA_PALETTE_COLORS; i++) {
        MEM_PTR(u16, AREA_PALETTE_UPLOAD_ROW(AREA_PALETTE_BATL_OVR_ROW))[i] = MEM_PTR(u16, AREA_PALETTE_ARENA_ROW(AREA_PALETTE_BATL_OVR_ROW))[i] | PSX_COLOR_STP_BIT;
    }
    for (i = 0; i < 16; i++) {
        MEM_PTR(u16, AREA_PALETTE_UPLOAD_ROW(AREA_PALETTE_BMAGIC_ROW))[i] = MEM_PTR(u16, AREA_PALETTE_ARENA_33C00)[i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy->rows[AREA_PALETTE_BATL_OVR_ROW].colors[0] = g_AreaPaletteArena->rows[AREA_PALETTE_BATL_OVR_ROW].colors[0];
    g_AreaPaletteCopy->rows[AREA_PALETTE_BMAGIC_ROW].colors[0]   = g_AreaPaletteArena->rows[AREA_PALETTE_BMAGIC_ROW].colors[0];
    g_GfxPalettePending                                          = 1;
}

#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.h"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.h"

/* func_801EF064 */

#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.h"

/* func_801EF0A8 */
MATCH void BMagic_LavaburstChildRun(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(g_BMagicLavaburstChildRoutines, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags & 0x1) {
        if (SELF(PartyMember)->header.step != 0) {
            if (SELF(PartyMember)->header.step < 4) {
                Battle_ProjectRange();
                Area_AddGridActor();
                Effect_SetActiveActorMatrix();
                Effect_DrawShadedDisc();
                BMagic_DrawDarkRing();
                PopMatrix();
            }
        }
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF174 */
MATCH void BMagic_LavaburstChildLaunch(void) {
    PartyMember* work;
    PartyMember* sprite;
    s16*         angle;
    u8           count;

    count                     = SELF(PartyMember)->unk_09 - 1;
    SELF(PartyMember)->unk_09 = count;
    if (!(count & BYTE_MASK)) {
        angle                          = &g_ScratchPad.cells.halves[2];
        *angle                         = SELF(PartyMember)->param.unk_0B << 9;
        g_ScratchPad.cells.halves[0]   = (RANDOM_MASK(0x10)) + 0x18;
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + rsin(*angle) * g_ScratchPad.cells.halves[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + rcos(*angle) * g_ScratchPad.cells.halves[0];
        SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
        SELF(PartyMember)->unk_0C      = 0x20000;
        SELF(PartyMember)->unk_10      = 0;
        SELF(PartyMember)->unk_14      = TO_COORD(1536);
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->unk_0C;
        SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->unk_10;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->unk_14;
        SELF(PartyMember)->unk_0C      = -0x2000;
        SELF(PartyMember)->unk_10      = 0;
        SELF(PartyMember)->unk_20      = 0x600000;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->unk_25 = 0x1D;
        SELF(PartyMember)->unk_26 = 0;
        SELF(PartyMember)->unk_27 = 0x1A;
        SELF(PartyMember)->unk_28 = 1;
        work                      = SELF(PartyMember);
        work->unk_48              = 2;
        work->scale.x             = 0x10000;
        work->scale.y             = 0x10000;
        SELF(PartyMember)->unk_5D = 0;
        SELF(PartyMember)->unk_5E = 0;
        SELF(PartyMember)->unk_5F = 0;
        SELF(PartyMember)->unk_5C = 0;
        SELF(PartyMember)->unk_2A = 0;
        SELF(PartyMember)->unk_29 = 4;
        sprite                    = SELF(PartyMember);
        sprite->unk_2B            = 1;
        sprite->unk_2C.value      = 0;
        SELF(PartyMember)->unk_24 = 0;
        Script_Select(0);
        SELF(PartyMember)->param.unk_0B = 0;
        SELF(PartyMember)->unk_09       = 16;
        SELF(PartyMember)->timer        = 16;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF420 */
MATCH void BMagic_LavaburstChildRise(void) {
    PartyMember* work;
    PartyMember* owner;
    u8           count;
    u8           i;
    u8           slot;

    work = SELF(PartyMember);
    work->pos.x.fixed += work->unk_0C;
    work->pos.y.fixed += work->unk_10;
    work->unk_14 -= work->unk_20;
    work->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + work->unk_14;
    work->param.unk_0B += 8;
    count                     = SELF(PartyMember)->unk_09 - 1;
    SELF(PartyMember)->unk_09 = count;
    if (!(count & BYTE_MASK)) {
        if (SELF(PartyMember)->unk_04 & 1) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
        } else {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        }
        SELF(PartyMember)->unk_04 = 0;
        for (i = 0; i < 8; i++) {
            slot = BMagic_AllocEffect();
            if (slot != GAME_NONE) {
                owner                                  = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].unk_0B       = i;
                BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
                SELF(PartyMember)->unk_04++;
            }
        }
        Script_Select(1);
        g_AreaCameraAngle.vx += 0x14;
        SELF(PartyMember)->unk_09 = 4;
        SELF(PartyMember)->header.step += 1;
    }
}

MATCH void func_801EF5C0(void) {
    s16* state;
    u16  angle;
    u8   timer;

    Script_AnimStepOnce();
    if (SELF(PartyMember)->unk_09 & 0x1) {
        state = &g_AreaCameraAngle.vx;
        angle = *state + 0x14;
    } else {
        state = &g_AreaCameraAngle.vx;
        angle = *state - 0x14;
    }
    *state                    = angle;
    timer                     = SELF(PartyMember)->unk_09 - 1;
    SELF(PartyMember)->unk_09 = timer;
    if (!(timer & BYTE_MASK)) {
        g_AreaCameraAngle.vx = -0x2AAU;
        SELF(PartyMember)->header.step += 1;
    }
}

MATCH void func_801EF674(void) {
    u8 timer;

    timer = SELF(PartyMember)->timer;
    if (timer != 0) {
        SELF(PartyMember)->timer = timer - 2;
    }
    if (Script_AnimStepOnce() & BYTE_MASK) {
        SELF(PartyMember)->header.step += 1;
    }
}

MATCH void func_801EF6D8(void) {
    PartyMember* work;

    if (SELF(PartyMember)->unk_04 == 0) {
        work               = (PartyMember*)g_BattleEffectBattler;
        work->param.unk_0B = work->param.unk_0B - 1;
        Effect_Reset();
    }
}

#include "overlays/bmagic/shared/Effect_SetActiveActorMatrix.h"
