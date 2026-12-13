#ifndef UI_TEXT_LAYOUT_H
#define UI_TEXT_LAYOUT_H

#include "engine/ui/text/lookup.h"

/* A layout lives for one draw, including nested inserts. Keep the retail cursor
 * for byte consumption and timing, and apply advances only to output coordinates. */
#if MATCHING
#define TEXT_PEN(left, height)
#define TextPlace(pen, x, y, glyph, style, palette, source) 0
#define TextNewline(pen)                                    ((void)0)
#define TextX(pen, x)                                       (x)
#define TextY(pen, y)                                       (y)
#define UI_TextDrawCell(pen, x, y, color, count, text)      UI_TextDraw(x, y, color, count, text)
#define UI_TextDrawRun(pen, color, count, text)             UI_TextDrawGlyphs(color, count, text)
#define UI_TextDrawAnimated(pen, color, text)               UI_TextDrawGlyph(color, text)
#else
typedef struct TextPen {
    s32 left, height;
    s32 dx, dy;
    s32 x, y;
} TextPen;

#define TEXT_PEN(left, height)                    \
    TextPen  layout = {left, height, 0, 0, 0, 0}; \
    TextPen* pen    = &layout
#define TextX(pen, x0) ((pen)->x)
#define TextY(pen, y0) ((pen)->y)

static inline void TextNewline(TextPen* pen) {
    pen->dx = 0;
}

static inline int TextPlace(TextPen* pen, int x, int y, int glyph, int style, int palette, const u8* source) {
    pen->x = x + pen->dx;
    pen->y = y + pen->dy;
    if (HOOK_VALUE(HOOK_TEXT_WRAP, 0, pen->x, pen->y, pen->left, style, source)) {
        pen->dx = pen->left - x;
        pen->dy += pen->height;
        pen->x = pen->left;
        pen->y += pen->height;
    }
    pen->dx += HOOK_VALUE(HOOK_TEXT_ADVANCE, 8, glyph, style, source) - 8;
    return HOOK_EVENT(HOOK_TEXT_DRAW, pen->x, pen->y, glyph, style, palette, source, GFX_LAYER_UI);
}

void UI_TextDrawCell(TextPen* pen, s16 x, s16 y, s32 palette, u32 byte_count, u8* text);
void UI_TextDrawAnimated(TextPen* pen, s32 color, u8* text);
#endif
#endif
