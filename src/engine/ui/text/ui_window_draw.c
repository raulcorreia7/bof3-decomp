/* The window, icon, frame and outline drawing. */
#include "engine/game/00/game_00.h"

MATCH void UI_WindowDraw(u16 x, u16 y, u16 width, u16 height, s32 frame_flags, u8 palette) {
    RECT*     texture_window;
    POLY_FT4* primitive;
    s32       color;
    s32       style;
    s32       clut_y;
    s32       clut_x;
    u8        flags;

    flags = frame_flags;
    style = frame_flags & 0xF;
    color = (style == 1) ? 0x48 : 0xAC;

    texture_window    = (RECT*)g_GfxPrimCursor;
    g_GfxPrimCursor   = (u8*)(texture_window + 1);
    texture_window->y = 240;
    texture_window->x = 0;
    setWH(texture_window, 16, 16);
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y), texture_window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));

    primitive = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(primitive);
    if (style == 2) {
        clut_x = (palette << 5) | 0x10;
        clut_y = 0x1E1;
        PSX_SET_SEMI_TRANSPARENT(primitive);
    } else {
        clut_x = palette << 5;
        clut_y = 0x1E1;
    }
    primitive->b0 = color;
    primitive->g0 = color;
    primitive->r0 = color;
    setXY4(primitive, x, y, x + 4, y, x, y + height, x + 4, y + height);
    setUV4(primitive, x, y, x + 4, y, x, y + height, x + 4, y + height);
    if (flags & 0x80) {
        primitive->y0 += 4;
        primitive->v0 += 4;
    }
    if (flags & 0x20) {
        primitive->y2 -= 4;
        primitive->v2 -= 4;
    }
    setClut(primitive, clut_x, clut_y);
    primitive->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    primitive++;
    if (width < 256) {
        *primitive = primitive[-1];
        setXY4(primitive, x + 4, y, x - 4 + width, y, x + 4, y + height, x - 4 + width, y + height);
        setUV4(primitive, 0, 0, width - 8, 0, 0, height, width - 8, height);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    } else {
        *primitive = primitive[-1];
        setXY4(primitive, x + 4, y, x + (width >> 1), y, x + 4, y + height, x + (width >> 1), y + height);
        setUV4(primitive, 0, 0, (width >> 1) - 4, 0, 0, height, (width >> 1) - 4, height);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
        primitive++;
        *primitive = primitive[-1];
        setXY4(primitive, x + (width >> 1), y, (x + (width >> 1)) + ((width >> 1) - 4), y, x + (width >> 1), y + height, (x + (width >> 1)) + ((width >> 1) - 4), y + height);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    }
    primitive++;
    *primitive = primitive[-1];

    setXY4(primitive, x + width - 4, y, x + width, y, x + width - 4, y + height, x + width, y + height);
    setUV4(primitive, x + width - 4, y, x + width, y, x + width - 4, y + height, x + width, y + height);
    if (flags & 0x40) {
        primitive->y1 += 4;
        primitive->v1 += 4;
    }
    if (flags & 0x10) {
        primitive->y3 -= 4;
        primitive->v3 -= 4;
    }
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));

    texture_window    = (RECT*)g_GfxPrimCursor;
    g_GfxPrimCursor   = (u8*)(texture_window + 1);
    texture_window->x = 0;
    texture_window->y = 0;
    texture_window->h = 256;
    texture_window->w = 256;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y), texture_window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
}

MATCH void func_801AE984(s32 sprite_x, s32 sprite_y, s32 texture_index, s32 dimmed) {
    SPRT_8* sprite;

    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    sprite = (SPRT_8*)g_GfxPrimCursor;
    SetSprt8(sprite);
    if ((dimmed & BYTE_MASK) == 0) {
        setRGB0(sprite, 127, 127, 127);
    } else {
        setRGB0(sprite, 40, 40, 40);
    }

    setXY0(sprite, (sprite_x + 1), sprite_y);
    setUV0(sprite, (((texture_index & BYTE_MASK) * 8) - 56), 248);
    setClut(sprite, 192, STAGE_PALETTE_Y);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT_8));
}

/* func_801AEA80 */
/* Draws one 8x8 icon sprite at a screen position. */
MATCH void UI_IconDraw(s32 sprite_x, s32 sprite_y, s32 icon_id, s32 dimmed) {
    SPRT_8* sprite;
    s16     clut;

    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    sprite = (SPRT_8*)g_GfxPrimCursor;
    SetSprt8(sprite);
    if ((dimmed & BYTE_MASK) == 0) {
        setRGB0(sprite, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    } else {
        setRGB0(sprite, 64, 64, 64);
    }

    setXY0(sprite, sprite_x, sprite_y);
    setUV0(sprite, (((icon_id & BYTE_MASK) * 8) + 56), 248);
    switch (icon_id & BYTE_MASK) {
        case 1:
        case 3:
        case 0xF:
            clut = getClut(224, 480);
            break;
        default:
            clut = getClut(192, 480);
            break;
    }
    sprite->clut = clut;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT_8));
}

/* func_801AEBA0 */
/* Draws the border lines of a window frame in the window style color. */
MATCH void UI_WindowDrawFrame(s16 frame_x, s16 frame_y, s16 frame_width, s16 frame_height, s32 mode_pair_flag) {
    s16 x;
    s16 far_x;
    u16 color;
    u8  r;
    u8  g;
    u8  b;
    u8  mode_a;
    u8  mode_b;

    mode_a = 2;
    if ((mode_pair_flag & 0x1) == 0) {
        mode_a = 1;
    }
    mode_b = 1;
    if ((mode_pair_flag & 0x1) == 0) {
        mode_b = 2;
    }

    x     = frame_x;
    far_x = frame_y + frame_height;

    color = *(u16*)(MEM_PTR(u8, 0x80033A08u) + ((GAME_WINDOW_STYLE << 6) | 0x20));
    r     = PSX_COLOR_R(color) << 3;
    g     = PSX_COLOR_G(color) << 3;
    b     = PSX_COLOR_B(color) << 3;

    GFX_DrawLine(x, frame_y, x, far_x - 1, r, g, b, mode_a);
    GFX_DrawLine(x, far_x, x + frame_width - 1, far_x, r, g, b, mode_b);
    GFX_DrawLine(x + frame_width, far_x, x + frame_width, frame_y + 1, r, g, b, mode_b);
    GFX_DrawLine(x + frame_width, frame_y, x + 1, frame_y, r, g, b, mode_a);
}

/* Draws the four edges and the cut corners of the rectangle at (x, y) in the colour row of the window style; the high nibble of the flag byte cuts the corners. */
#ifdef NON_MATCHING
NON_MATCHING void UI_WindowDrawOutline(s32 x, s32 y, s32 width, s32 height, s32 flags) {
    u16 corner[4];
    s16 left;
    u16 color;
    s32 bottom;
    s32 right;
    s32 mode_flag;
    u8  r;
    u8  g;
    u8  b;
    s32 mode_a;
    u8  mode_b;
    s32 i;
    s32 bit;
    s32 index;

    left      = x;
    color     = *(u16*)((u8*)D_80033A08 + ((GAME_WINDOW_STYLE << 6) | 0x20));
    r         = PSX_COLOR_R(color) << 3;
    g         = PSX_COLOR_G(color) << 3;
    b         = PSX_COLOR_B(color) << 3;
    mode_flag = flags & 1;
    if (mode_flag == 0) {
        mode_a = 1;
        mode_b = 2;
    } else {
        mode_a = 2;
        mode_b = 1;
    }
    bit = 1;
    i   = 0;
    do {
        index = i & BYTE_MASK;
        if (bit & ((u8)flags >> 4)) {
            corner[index] = 3;
        } else {
            corner[index] = 0;
        }
        i++;
        bit *= 2;
    } while ((i & BYTE_MASK) < 4U);
    bottom = y + height;
    GFX_DrawLine(left, y + corner[0], left, bottom - (corner[2] + 1), r, g, b, mode_a);
    if ((s16)corner[0] != 0) {
        GFX_DrawLine(left, bottom - (corner[2] + 1), x + corner[2], bottom, r, g, b, mode_b);
    }
    right = x + width;
    GFX_DrawLine(x + corner[2], bottom, right - (corner[3] + 1), bottom, r, g, b, mode_b);
    if ((s16)corner[1] != 0) {
        GFX_DrawLine(right - (corner[3] + 1), bottom, right, bottom - corner[3], r, g, b, mode_b);
    }
    GFX_DrawLine(right, bottom - corner[3], right, y + (corner[1] + 1), r, g, b, mode_b);
    if ((s16)corner[2] != 0) {
        GFX_DrawLine(right, y + (corner[1] + 1), right - corner[1], y, r, g, b, mode_a);
    }
    GFX_DrawLine(right - corner[1], y, x + (corner[0] + 1), y, r, g, b, mode_a);
    if ((s16)corner[3] != 0) {
        GFX_DrawLine(x + (corner[0] + 1), y, left, y + corner[0], r, g, b, mode_a);
    }
}
#else
INCLUDE_ASM(UI_WindowDrawOutline);
#endif
