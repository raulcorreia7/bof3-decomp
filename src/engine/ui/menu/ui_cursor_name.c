/* The name drawn at the cursor. */
#include "engine/game/00/game_00.h"

/* draws the underline of the current name-entry letter: bright when the mode is 0, dim otherwise */
/* func_801AE214 */
MATCH void UI_CursorDrawName(s32 line_x, s32 line_y, s32 line_length, s32 line_mode) {
    s32      x;
    s32      y;
    u8       mode;
    s32      delta;
    u8       color;
    LINE_F2* line;

    line = GFX_CURSOR(LINE_F2);
    x    = line_x;
    y    = line_y;
    /* FAKE: the block holds this run in place; without it the match is 97.44%. */
    do {
        delta = line_length;
        SetLineF2(line);
        mode  = line_mode;
        color = 40;
        if (mode == 0) {
            color = 140;
        }
        line->r0 = color;
        line->g0 = color;
    } while (0);
    line->b0 = color;
    line->x0 = x;
    line->x1 = (x + delta);
    line->y1 = y;
    line->y0 = y;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801AE2B0 */
MATCH void UI_CursorDrawBox(s16 quad_x, s16 quad_y, s32 quad_width, s32 quad_height, u8 use_frame_shade) {
    POLY_F4* prim;
    u32      shade;
    s16      x;
    s16      y;
    s32      width;
    s32      height;
    s32      width_plus_1;
    s32      height_plus_1;

    x      = quad_x;
    y      = quad_y;
    width  = quad_width;
    height = quad_height;
    if (use_frame_shade != 0) {
        shade = (((g_FrameCount & 0x8) ? (g_FrameCount & 0x6) : (~g_FrameCount & 0x6)) << 5) | 0x3F;
    } else {
        shade = 0xFF;
    }
    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setRGB0(prim, shade, shade, 0);
    setXY0(prim, x, y);
    width_plus_1  = (width & BYTE_MASK) + 1;
    prim->x1      = width_plus_1 + x;
    prim->y1      = y;
    prim->x2      = x;
    height_plus_1 = (height & BYTE_MASK) + 1;
    prim->y2      = height_plus_1 + y;
    prim->x3      = width_plus_1 + x;
    prim->y3      = height_plus_1 + y;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
}
