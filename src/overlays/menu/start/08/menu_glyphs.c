/* Glyph cell drawing. */
#include "start_08.h"
#include "sys/actor.h"

static void Menu_SetGlyphPage(u16 line_index);

#define GLYPH_COL(c) ((u8)((c) % 21))
#define GLYPH_ROW(c) ((u8)((c) / 21))

/* func_801E33E8 */
MATCH u8* Menu_DrawGlyphAt(s16 x, s16 y, u8 color, u8* cursor, u8 glyph_left, u8 glyph_right) {
    POLY_FT4* poly;

    Menu_SetGlyphPage(0);
    poly = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(poly);
    switch (*cursor) {
        case 0:
        case 1:
        case 255:
            return cursor + 1;
        case 21:
            cursor += 1;
            setXYWH(poly, x, y, glyph_right - glyph_left, 12);
            setUVWH(poly, glyph_left + ((*cursor + 0x64) % 21) * 12, ((*cursor + 0x64) / 21) * 12, glyph_right - glyph_left, 12);
            setRGB0(poly, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, 0);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
            return cursor + 1;
        case 18:
        case 19:
            cursor += 1;
            setXYWH(poly, x, y, glyph_right - glyph_left, 12);
            setUVWH(poly, glyph_left + GLYPH_COL(*cursor) * 12, GLYPH_ROW(*cursor) * 12, glyph_right - glyph_left, 12);
            setRGB0(poly, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, 256);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
            return cursor + 1;
        default:
            setXYWH(poly, x, y, glyph_right - glyph_left, 12);
            if (*cursor < 0x5B) {
                setUVWH(poly, glyph_left + GLYPH_COL(*cursor) * 12, GLYPH_ROW(*cursor) * 12, glyph_right - glyph_left, 12);
            } else {
                setUVWH(poly, glyph_left + ((*cursor + 0x23) % 21) * 12, ((*cursor + 0x23) / 21) * 12, glyph_right - glyph_left, 12);
            }
            setRGB0(poly, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, 0);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
            return cursor + 1;
    }
}

/* func_801E3E34 */
MATCH static void Menu_SetGlyphPage(u16 line_index) {
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, line_index));
}
