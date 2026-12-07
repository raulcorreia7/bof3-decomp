/* magic082: code that recurs in other battle magic overlays. */
#include "magic082_03.h"

/* Draws a semi-transparent disc of the given radius round the effect's screen point as eight shaded triangles, bright at the centre and dark at the rim. */
/* Sets the battle magic x position in fixed point. */
/* func_801F0A84 */
MATCH void BMagic_SteroidsSpikeDrawGlow(s32 radius) {
    POLY_G3* prim;
    s32      tpage;
    s32      i;

    g_ScratchPad.cells.halves[0] = radius;
    i                            = 0;
    do {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value, SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), g_ScratchPad.cells.halves[0]));
        setRGB0(prim, 0x80, 0x80, 0x80);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
        i++;
    } while (i < 8);
}

/* D_801F0C9C */
u8 g_BMagicSteroidsOuterColors[4][4][3] = {{{96, 192, 96}, {80, 160, 80}, {96, 192, 96}, {80, 160, 80}},
                                           {{96, 96, 192}, {80, 80, 160}, {96, 96, 192}, {80, 80, 160}},
                                           {{192, 64, 64}, {160, 48, 48}, {192, 64, 64}, {160, 48, 48}},
                                           {{192, 192, 96}, {160, 160, 80}, {192, 192, 96}, {160, 160, 80}}};

/* D_801F0CCC */
u8 g_BMagicSteroidsInnerColors[4][4][3] = {{{80, 160, 80}, {64, 128, 64}, {80, 160, 80}, {64, 128, 64}},
                                           {{80, 80, 160}, {64, 64, 128}, {80, 80, 160}, {64, 64, 128}},
                                           {{160, 48, 48}, {128, 32, 32}, {160, 48, 48}, {128, 32, 32}},
                                           {{160, 160, 80}, {128, 128, 64}, {160, 160, 80}, {128, 128, 64}}};

/* D_801F0CFC */
u8 g_BMagicSteroidsRingColors[4][3] = {{3, 5, 2}, {2, 3, 5}, {5, 3, 2}, {5, 5, 2}};

/* D_801F0D08 */
u8 g_BMagicSteroidsGlowColors[4][3] = {{1, 5, 1}, {1, 1, 5}, {5, 1, 1}, {5, 5, 1}};
