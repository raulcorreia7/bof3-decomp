#include "engine/game/00/game_00.h"

/* func_801AF0F4 */
MATCH void GFX_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b, s32 blend) {
    LINE_F2* line;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, blend, 896, 256);
    GFX_AddDrawMode(tpage);
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    setXY2(line, x0, y0, x1, y1);
    setRGB0(line, r, g, b);
    PSX_SET_SEMI_TRANSPARENT(line);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}
