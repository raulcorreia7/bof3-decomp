#include "magic060_00.h"

#ifdef NON_MATCHING
/* Draws the targeted enemy's resistance bar: one 12x12 textured segment per element. */
/* func_801EFCE8 */
NON_MATCHING void BMagic_IdentifyDrawResistances(s32 x, s32 y) {
    POLY_FT4*  prim;
    const u16* u_cell;
    const u16* v_cell;
    s32        selector;
    s32        i;

    selector = g_Battle.target_selector - 3;
    for (i = 0; i < 6; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        setXYWH(prim, x, y, 12, 12);
        g_ScratchPad.cells.words[1] = 0x30;
        switch (i) {
            case 0:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_FIRE] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 1:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_FROST] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 2:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_ELECTRIC] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 3:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_WIND] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 4:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_EARTH] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 5:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_HOLY] < 4) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
        }
        u_cell = &g_BMagicIdentifyResistanceCells[i].x;
        v_cell = &g_BMagicIdentifyResistanceCells[i].y;
        setRGB0(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x3C0, 0x100);
        prim->clut  = GetClut(0, 0x1E0);
        setUV4(prim, *u_cell, *v_cell, *u_cell + 12, *v_cell, *u_cell, *v_cell + 12, *u_cell + 12, *v_cell + 12);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
        x += 20;
    }
}
#else
INCLUDE_ASM(BMagic_IdentifyDrawResistances);
#endif
