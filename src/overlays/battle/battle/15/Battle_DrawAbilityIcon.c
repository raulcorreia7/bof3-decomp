#include "battle_15.h"

/* func_800B1DAC */
MATCH void Battle_DrawAbilityIcon(s16 x, s16 y, u8 ability_type) {
    SPRT* sprt;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256) & HALF_MASK);
    sprt = (SPRT*)g_GfxPrimCursor;
    setClut(sprt, s_BattleAbilityIcon[ability_type] * 16, STAGE_PALETTE_Y + 26);
    setRGB0(sprt, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    setXY0(sprt, x, y);
    setUV0(sprt, (s_BattleAbilityIcon[ability_type] % 6) * 40, (s_BattleAbilityIcon[ability_type] / 6) * 24);
    setWH(sprt, 40, 24);
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}
