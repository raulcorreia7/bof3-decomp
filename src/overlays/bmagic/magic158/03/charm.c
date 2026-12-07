/* magic158: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic158_03.h"

static void     BMagic_MonopolizeStarSetMatrix(void);
static Callback s_BMagicCharmMoteStepHandlers[];

/* func_801EED04 */
static void BMagic_SpawnHiddenEffects(void);
static void BMagic_CharmMoteDraw(void);
static void BMagic_DispatchEffectMode(void);

#include "overlays/bmagic/shared/Effect_RunSlotsWithSetup.inc.c"

#include "overlays/bmagic/shared/BMagic_SpawnHiddenEffects.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEEF0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* BMagic_CharmMoteRun */
/* BMagic_CharmMoteRun */
/* func_801EEF34 */
MATCH static void BMagic_CharmMoteRun(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(s_BMagicCharmMoteStepHandlers, BMagic_MonopolizeStarSetMatrix, BMagic_CharmMoteDraw);
}

/* At the ticker's zero, places the effect half a cell from the battler by the angle byte 0x0B and starts its rise from a random tint row. */
/* func_801EEFBC */
MATCH static void BMagic_CharmMoteStart(void) {
    u8   count;
    s32  phase;
    s32  entry;
    s16* angle_cell;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        angle_cell                          = &g_ScratchPad.cells.halves[2];
        phase                               = SELF(PartyMember)->param.timer & 0xF;
        *angle_cell                         = phase << 8;
        /* kept: (s16) types the rsin angle; without it GCC folds the two shifts and the body is 4 bytes short. */
        SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin((s16)(phase << 8)), 0x8000);
        SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(*angle_cell), 0x8000);
        SELF(PartyMember)->pos.z.fixed      = g_BattleEffectBattler->pos.z.fixed + TO_COORD(1152);
        entry                               = RANDOM_MASK(7) * 3;
        SELF(PartyMember)->tint.bytes.rgb.r = D_801EF76C[entry];
        SELF(PartyMember)->tint.bytes.rgb.g = D_801EF76C[entry + 1];
        SELF(PartyMember)->tint.bytes.rgb.b = D_801EF76C[entry + 2];
        SELF(PartyMember)->vars[2]          = 0x80;
        SELF(PartyMember)->vars[5]          = -0x10;
        SELF(PartyMember)->arg.count        = 8;
        SELF(PartyMember)->timer            = 2;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF140 */
MATCH static void BMagic_CharmMoteToOwner(void) {
    u8 count;
    u8 timer;

    count                               = SELF(PartyMember)->arg.count;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(SELF(PartyMember)->pos.z) - 0x60;
    if ((count & BYTE_MASK) != 0x10) {
        SELF(PartyMember)->arg.count = count + 1;
    }
    timer = SELF(PartyMember)->timer;
    if (timer != 16) {
        SELF(PartyMember)->timer = timer + 2;
    }
    if (COORD_INT(SELF(PartyMember)->pos.z) == COORD_INT(g_BattleEffectBattler->pos.z)) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF1C8 */
MATCH static void BMagic_CharmMoteDrift(void) {
    s16* angle_cell;
    u8   phase;

    angle_cell  = &g_ScratchPad.cells.halves[2];
    phase       = SELF(PartyMember)->param.timer & 0xF;
    *angle_cell = phase << 8;
    SELF(PartyMember)->pos.x.fixed += FIXED_MUL(rsin(phase << 8), 0x1000);
    SELF(PartyMember)->pos.y.fixed += FIXED_MUL(rcos(*angle_cell), 0x1000);
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    if (--SELF(PartyMember)->timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
        SELF(PartyMember)->pick.vars    = 0;
    }
}

#include "overlays/bmagic/shared/BMagic_SetupEffectMatrix.h"

/* func_801EF2F0 */
MATCH static void BMagic_MonopolizeStarSetMatrix(void) {
    BMAGIC_SETUP_EFFECT_MATRIX();
}

/* func_801EF3EC */
MATCH static void BMagic_CharmMoteDraw(void) {
    POLY_F4* prim;
    long     depth;
    long     flag;
    s32      tpage;
    s32      i;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 2;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 4;
    g_ScratchPad.cells.halves[3] = (s8)SELF(PartyMember)->tint.bytes.rgb.r * SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.bytes.rgb.g * SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.bytes.rgb.b * SELF(PartyMember)->timer;
    for (i = 0; i < 10; i += 2) {
        prim = GFX_CURSOR(POLY_F4);
        SetPolyF4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin((i + 1) * 0x199), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos((i + 1) * 0x199), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[0].vz = 0;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i * 0x199), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i * 0x199), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz = 0;
        if (i == 8) {
            g_ScratchPad.cells.halves[2] = 0;
        } else {
            g_ScratchPad.cells.halves[2] = (i + 2) * 0x199;
        }
        g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz = 0;
        setVector(&g_ScratchPadVectors[3], 0, 0, 0);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_F4));
    }
}

/* func_801EF708 */

/* D_801EF788 */
static Callback s_BMagicCharmMoteStepHandlers[3] = {BMagic_CharmMoteStart, BMagic_CharmMoteToOwner, BMagic_CharmMoteDrift};
