#ifndef HOOKS_TEXT_H
#define HOOKS_TEXT_H

#include "hooks/mods.h"

/* A layout lives for one draw, including nested inserts. Keep the retail cursor
 * for byte consumption and timing, and apply advances only to output coordinates. */
#if !HOOKS_ENABLED
#define TextGet(source, family, group, slot) ((void)0)
#define TEXT_PEN(left, height)
#define TextPlace(pen, x, y, glyph, style, palette, source) 0
#define TextNewline(pen)                                    ((void)0)
#define TextX(pen, x)                                       (x)
#define TextY(pen, y)                                       (y)
#define UI_TextDrawCell(pen, x, y, color, count, text)      UI_TextDraw(x, y, color, count, text)
#define UI_TextDrawRun(pen, color, count, text)             UI_TextDrawGlyphs(color, count, text)
#define UI_TextDrawAnimated(pen, color, text)               UI_TextDrawGlyph(color, text)
#else
/* A shared offset can name multiple slots. Observe the selector while it is still available. */
static inline void TextGet(const u8* source, int family, int group, s16 slot) {
    (void)HOOK_EVENT(HOOK_TEXT_GET, source, family, group, slot, g_GameAreaId);
}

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

u8*  UI_TextDrawRun(TextPen* pen, u8 palette, u8 byte_count, u8* text);
void UI_TextDrawCell(TextPen* pen, s16 x, s16 y, s32 palette, u32 byte_count, u8* text);
void UI_TextDrawAnimated(TextPen* pen, s32 color, u8* text);
#endif
#endif
