/* magic053: code that recurs in other battle magic overlays. */
#include "magic053_03.h"

#include "overlays/bmagic/shared/BMagic_CombustionSparkPlace.inc.c"

/* func_801EFF24 */
MATCH void BMagic_LavaburstSparkExpand(void) {
    PartyMember* task;
    s16*         angle_cell;
    s32          direction;
    s32          velocity;

    task       = SELF(PartyMember);
    angle_cell = &g_ScratchPad.cells.halves[2];
    direction  = task->param.timer;
    task->vars[0] += 2;
    *angle_cell                    = direction << 9;
    velocity                       = rsin((s16)(direction << 9)) * SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + velocity;
    velocity                       = rcos(*angle_cell) * SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + velocity;
    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0018 */
MATCH void BMagic_LavaburstSparkFade(void) {
    s16* angle_cell;
    s32  phase;
    u8   count;

    angle_cell = &g_ScratchPad.cells.halves[2];
    phase      = SELF(PartyMember)->param.timer;
    SELF(PartyMember)->vars[0] += 1;
    *angle_cell                    = phase << 9;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + rsin((s16)(phase << 9)) * SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * SELF(PartyMember)->vars[0];
    count                          = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer       = count;
    if (count == 0) {
        g_BattleEffectBattler->pick.vars -= 1;
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801F01C0 */
MATCH void BMagic_LavaburstRecordDraw(void) {
    POLY_FT4* prim;
    u16*      clut;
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
    clut  = &prim->clut;
    *clut = GetClut(0, 482);
    setUVWH(prim, 0, 128, 32, 32);
    setRGB0(prim, D_1F80000A, D_1F80000A, D_1F80000A);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth,
                  &flag);
    GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_FT4));
}

/* func_801F0494 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F04F8 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"
