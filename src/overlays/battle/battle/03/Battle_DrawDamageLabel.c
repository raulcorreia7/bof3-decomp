#include "battle_03.h"

/* func_801D9804 */
MATCH void Battle_DrawDamageLabel(s32 x, s32 y, s32 palette, s32 label) {
    SPRT* packet;
    u16   clut;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    packet       = (SPRT*)g_GfxPrimCursor;
    clut         = GetClut((palette & BYTE_MASK) << 4, STAGE_PALETTE_Y);
    packet->clut = clut;
    setRGB0(packet, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    setUV0(packet, ((label & BYTE_MASK) * 24 + 104), 208);
    setXY0(packet, x, y);
    setWH(packet, 24, 8);
    SetSprt(packet);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}
