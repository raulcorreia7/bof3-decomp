#include "magic060_00.h"

/* Draws the targeted enemy's resistance bar: one 12x12 textured segment per element. */
/* func_801EFCE8 */
MATCH static void BMagic_IdentifyDrawResistances(s32 x, s32 y) {
    POLY_FT4* prim;
    s32       selector;
    s32       i;

    selector = g_Battle.target_selector - 3;
    for (i = 0; i < 6; i++, x += 20) {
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
        setRGB0(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, 0x100);
        prim->clut  = GetClut(0, 0x1E0);
        setUVWH(prim, g_BMagicIdentifyResistanceCells[i].x, g_BMagicIdentifyResistanceCells[i].y, 12, 12);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
    }
}
