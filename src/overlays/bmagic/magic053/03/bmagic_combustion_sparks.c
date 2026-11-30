/* magic053: code that recurs in other battle magic overlays. */
#include "magic053_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801EFE1C */
MATCH void BMagic_CombustionSparkPlace(void) {
    s32  r;
    s32  direction;
    s16* angle = &D_1F800004;

    r                              = rand();
    direction                      = SELF(PartyMember)->param.unk_0B;
    SELF(PartyMember)->unk_0C      = (r & 0x7) + 8;
    *angle                         = direction << 9;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + (rsin(*angle) * SELF(PartyMember)->unk_0C);
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + (rcos(*angle) * SELF(PartyMember)->unk_0C);
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    SELF(PartyMember)->unk_09      = 8;
    SELF(PartyMember)->timer       = 16;
    SELF(PartyMember)->header.step += 1;
}

MATCH void func_801EFF24(void) {
    PartyMember* task;
    s16*         angle_cell;
    s32          direction;
    s32          velocity;

    task       = SELF(PartyMember);
    angle_cell = &D_1F800004;
    direction  = task->param.unk_0B;
    task->unk_0C += 2;
    *angle_cell                    = direction << 9;
    velocity                       = rsin((s16)(direction << 9)) * SELF(PartyMember)->unk_0C;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + velocity;
    velocity                       = rcos(*angle_cell) * SELF(PartyMember)->unk_0C;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + velocity;
    if (--SELF(PartyMember)->unk_09 == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

MATCH void func_801F0018(void) {
    s16* angle_cell;
    s32  phase;
    u8   count;

    angle_cell = &D_1F800004;
    phase      = SELF(PartyMember)->param.unk_0B;
    SELF(PartyMember)->unk_0C += 1;
    *angle_cell                    = phase << 9;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + rsin((s16)(phase << 9)) * SELF(PartyMember)->unk_0C;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * SELF(PartyMember)->unk_0C;
    count                          = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer       = count;
    if (count == 0) {
        g_BattleEffectBattler->unk_04 -= 1;
        Actor_Clear();
    }
}

#include "overlays/bmagic/shared/Effect_SetActorMatrix.h"

/* func_801F01C0 */
MATCH void BMagic_LavaburstRecordDraw(void) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[0] = 0x100;
    D_1F80000A                   = SELF(PartyMember)->timer * 6;
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.halves[0]), FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(1536), g_ScratchPad.cells.halves[0]), FIXED_MUL(rsin(1536), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rcos(3584), g_ScratchPad.cells.halves[0]), FIXED_MUL(rsin(3584), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(2560), g_ScratchPad.cells.halves[0]), FIXED_MUL(rsin(2560), g_ScratchPad.cells.halves[0]), 0);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    /* FAKE: a volatile store keeps the clut write ahead of the texture-point stores; the best pure-C body is 0x2C8 against retail's 0x2D4. */
    FAKE_VOLATILE(u16, prim->clut) = GetClut(0, 482);
    setUVWH(prim, 0, 128, 32, 32);
    setRGB0(prim, D_1F80000A, D_1F80000A, D_1F80000A);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth,
                  &flag);
    GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_FT4));
}

/* func_801F0494 */

#include "overlays/bmagic/shared/BMagic_AllocEffect.h"

/* func_801F04F8 */

#include "overlays/bmagic/shared/Actor_Clear.h"
