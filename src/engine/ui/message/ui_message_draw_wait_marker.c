#include "engine/slus/slus.h"

/* When the graphics-flag word has bit 0x20, draws an 8x8 flat sprite at the position. */
/* func_801526F4 */
MATCH void UI_MessageDrawWaitMarker(s16 x, s16 y) {
    SPRT* prim;

    if (g_FrameCount & 0x20) {
        GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
        prim = GFX_CURSOR(SPRT);
        SetSprt(prim);
        setClut(prim, 192, STAGE_PALETTE_Y);
        setRGB0(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
        setWH(prim, 8, 8);
        setXY0(prim, x, y);
        setUV0(prim, 208, 248);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
    }
}
