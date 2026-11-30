/* magic222: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic222_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "sys/scene.h"

#include "overlays/bmagic/shared/BMagic_DispatchMode.h"

/* func_801EEC70 */
MATCH void BMagic_CombustionInit(void) {
    u32  slot;
    s32  i;
    u16* dst;
    u16* src;

    Battle_CenterCamera();
    Battle_ProjectRange();
    SELF(PartyMember)->param.unk_0B = 0;
    SELF(PartyMember)->unk_09       = 16;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(1, BMAGIC_EFFECT_COMBUSTION) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].arg.unk_09   = 16;
    SELF(PartyMember)->param.unk_0B += 1;
    slot                               = Battle_AllocEffect(1, BMAGIC_EFFECT_COMBUSTION) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.unk_09   = 16;
    SELF(PartyMember)->param.unk_0B += 1;
    /* Copies arena palette rows 26 and 2 into the work copy with STP set, then restores the first color of each. */
    for (i = 0, dst = g_AreaPaletteCopy->rows[AREA_PALETTE_BATL_OVR_ROW].colors, src = g_AreaPaletteArena->rows[AREA_PALETTE_BATL_OVR_ROW].colors; i < AREA_PALETTE_COLORS; i++) {
        *dst++ = *src++ | PSX_COLOR_STP_BIT;
    }
    {
        u16* row_dst;
        u16* row_src;

        for (i = 0, row_dst = g_AreaPaletteCopy->rows[AREA_PALETTE_BMAGIC_ROW].colors, row_src = g_AreaPaletteArena->rows[AREA_PALETTE_BMAGIC_ROW].colors; i < 16; i++) {
            *row_dst++ = *row_src++ | PSX_COLOR_STP_BIT;
        }
    }
    g_GfxPalettePending                                          = 1;
    g_AreaPaletteCopy->rows[AREA_PALETTE_BATL_OVR_ROW].colors[0] = g_AreaPaletteArena->rows[AREA_PALETTE_BATL_OVR_ROW].colors[0];
    g_AreaPaletteCopy->rows[AREA_PALETTE_BMAGIC_ROW].colors[0]   = g_AreaPaletteArena->rows[AREA_PALETTE_BMAGIC_ROW].colors[0];
}

#include "overlays/bmagic/shared/Effect_CountDownTimerQueueEffect.h"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.h"

/* func_801EEEE0 */

#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.h"

/* func_801EEF24 */
MATCH void BMagic_CombustionActorUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(g_BMagicCombustionActorStepRoutines, SELF(PartyMember)->header.step);
    if ((SELF(PartyMember)->header.flags & 0x1) && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EEFC8 */
MATCH void BMagic_CombustionActorPlace(void) {
    PartyMember* work;

    if (--SELF(PartyMember)->unk_09 == 0) {
        SELF(PartyMember)->unk_14       = TO_COORD(0x780);
        SELF(PartyMember)->unk_20       = TO_COORD(96);
        SELF(PartyMember)->pos.x.fixed  = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed  = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed  = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->unk_14;
        SELF(PartyMember)->unk_25       = 0x1D;
        SELF(PartyMember)->unk_26       = 0;
        SELF(PartyMember)->unk_27       = 0x1A;
        SELF(PartyMember)->unk_28       = 1;
        work                            = SELF(PartyMember);
        work->unk_48                    = 2;
        work->scale.x                   = 0x10000;
        work->scale.y                   = 0x10000;
        SELF(PartyMember)->unk_5D       = 0;
        SELF(PartyMember)->unk_5E       = 0;
        SELF(PartyMember)->unk_5F       = 0;
        SELF(PartyMember)->unk_5C       = 0;
        SELF(PartyMember)->unk_2A       = 0;
        SELF(PartyMember)->unk_29       = 4;
        SELF(PartyMember)->unk_2C.value = 0;
        SELF(PartyMember)->unk_2B       = 1;
        SELF(PartyMember)->unk_24       = 0;
        Script_Select(0U);
        SELF(PartyMember)->unk_09 = 0x10;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF148 */
MATCH void BMagic_CombustionActorFall(void) {
    u32 slot;
    u8  i;

    SELF(PartyMember)->unk_14 -= SELF(PartyMember)->unk_20;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->unk_14;
    if (--SELF(PartyMember)->unk_09 == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        for (i = 0; i < 8; i++) {
            slot                               = Battle_AllocEffect(1, BMAGIC_EFFECT_COMBUSTION) & BYTE_MASK;
            g_BattleEffects[slot].target.party = g_BattleEffectBattler;
            g_BattleEffects[slot].header.mode  = 2;
            g_BattleEffects[slot].unk_0B       = i;
            g_BattleEffectBattler->param.unk_0B += 1;
        }
        g_AreaCameraAngle.vx += 20;
        SELF(PartyMember)->unk_09 = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF274 */
MATCH void Effect_SwingCameraAngle(void) {
    BMAGIC_SWING_CAMERA(22);
}

/* func_801EF324 */
MATCH void BMagic_CombustionActorSpawnWave(void) {
    u8           count;
    u32          slot;
    PartyMember* work;

    count                     = SELF(PartyMember)->unk_09 - 1;
    SELF(PartyMember)->unk_09 = count;
    if (!(count & BYTE_MASK)) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        slot                               = Battle_AllocEffect(1, BMAGIC_EFFECT_COMBUSTION) & BYTE_MASK;
        work                               = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = 3;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffectBattler->param.unk_0B += 1;
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->unk_5C = 1;
        SELF(PartyMember)->unk_5D = 0x40;
        SELF(PartyMember)->unk_5E = 0x40;
        SELF(PartyMember)->unk_5F = 0x40;
        SELF(PartyMember)->unk_09 = 12;
        SELF(PartyMember)->header.step += 1;
    }
}

#include "overlays/bmagic/shared/Effect_StartTint.h"

/* func_801EF4F0 */
MATCH void BMagic_CombustionActorFade(void) {
    SELF(PartyMember)->unk_5D -= 0x10;
    SELF(PartyMember)->unk_5E -= 0x10;
    SELF(PartyMember)->unk_5F -= 0x10;
    SELF(PartyMember)->scale.x += 0x1800;
    if ((s8)SELF(PartyMember)->unk_5D == -0x80) {
        g_BattleEffectBattler->param.unk_0B -= 1;
        Effect_Reset();
    }
}

/* func_801EF5A4 */
MATCH void BMagic_CombustionShadowUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicCombustionShadowStepRoutines, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_CombustionDrawShadow();
        BMagic_DrawDarkRing();
        PopMatrix();
    }
}

/* func_801EF634 */
MATCH void BMagic_CombustionShadowPlace(void) {
    PartyMember* src;
    PartyMember* dst;

    if (--SELF(PartyMember)->unk_09 == 0) {
        src                      = g_BattleEffectBattler;
        dst                      = SELF(PartyMember);
        dst->pos.x.fixed         = src->pos.x.fixed;
        dst->pos.y.fixed         = src->pos.y.fixed;
        dst->pos.z               = src->pos.z;
        dst->unk_14              = 0;
        dst->unk_09              = 0;
        SELF(PartyMember)->timer = 38;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF6C8 */
MATCH void BMagic_CombustionShadowGrow(void) {
    SELF(PartyMember)->unk_09 += 1;
    SELF(PartyMember)->unk_14 += 6;
    if (SELF(PartyMember)->unk_09 == 0x10) {
        SELF(PartyMember)->header.step += 1;
    }
}

#include "overlays/bmagic/shared/Effect_CountDownAndStep.h"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.h"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.h"

/* func_801EF87C */
MATCH void BMagic_CombustionDrawShadow(void) {
    POLY_G3* prim;
    long     depth;
    long     flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->unk_14;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->unk_09 << 2;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]), FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;

    for (i = 1; i <= 64; i++) {
        prim = GFX_BeginPolyG3(1);
        GFX_STEP_TRIANGLE_FAN(i << 6, g_ScratchPad.cells.halves[0]);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, &depth, &flag);
        setRGB0(prim, LOHU(g_ScratchPad.cells.halves[5]), LOHU(g_ScratchPad.cells.halves[5]), LOHU(g_ScratchPad.cells.halves[5]));
        setRGB1(prim, LOHU(g_ScratchPad.cells.halves[5]), LOHU(g_ScratchPad.cells.halves[5]), LOHU(g_ScratchPad.cells.halves[5]));
        setRGB2(prim, LOHU(g_ScratchPad.cells.halves[5]), LOHU(g_ScratchPad.cells.halves[5]), LOHU(g_ScratchPad.cells.halves[5]));
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
}

#include "overlays/bmagic/shared/BMagic_DarkRingQuads.h"

/* func_801EFACC */
MATCH void BMagic_DrawDarkRing(void) {
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->unk_14;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->unk_14 * 2;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->unk_09 * 4;
    BMAGIC_DRAW_DARK_RING_QUADS(BMAGIC_LAYER_BEHIND_BATTLERS, 5);
}

/* func_801EFDEC */
MATCH void BMagic_CombustionSparkUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(g_BMagicCombustionSparkStepRoutines, Effect_SetActorMatrix_801F0168, BMagic_CombustionDrawSpark);
}
