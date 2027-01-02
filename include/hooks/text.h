#ifndef HOOKS_TEXT_H
#define HOOKS_TEXT_H

#include "hooks/mods.h"
#include "platform/attributes.h"

#if MATCHING && (defined(HOOK_ITEM_RECORD) || defined(HOOK_TEXT_DRAW_BEGIN) || defined(HOOK_TEXT_OCCLUDE) || \
                 defined(HOOK_TEXT_SPRITE) || defined(HOOK_TEXT_WINDOW_TILE))
  #error "Host text hooks are invalid in a matching build"
#endif

#if !defined(BOF3_PORT) && (defined(HOOK_TEXT_OCCLUDE) || defined(HOOK_TEXT_SPRITE) || defined(HOOK_TEXT_WINDOW_TILE))
  #error "Text occlusion requires a port build"
#endif

#ifndef HOOK_ITEM_RECORD
  #define HOOK_ITEM_RECORD(category, item_id, expr) (expr)
#endif

#ifndef HOOK_TEXT_DRAW_BEGIN
  #define HOOK_TEXT_DRAW_BEGIN(x, y, text) ((void)0)
#endif

/* Preserve submission order for hosts that draw translated glyphs in a later pass. */
#ifndef HOOK_TEXT_OCCLUDE
  #define HOOK_TEXT_OCCLUDE(x, y, width, height, flags) ((void)0)
#endif

/* A panel frame can cover glyphs outside the window fill. */
#ifndef HOOK_TEXT_SPRITE
  #define HOOK_TEXT_SPRITE(x, y, sprite_id, flags, rect) ((void)0)
#endif

/* Menu_DrawWindowFrame submits its tiled strips directly, outside UI_SpriteDraw. */
#ifndef HOOK_TEXT_WINDOW_TILE
  #define HOOK_TEXT_WINDOW_TILE(sprite, window) ((void)0)
#endif

/* A layout lives for one draw, including nested inserts. Keep the retail cursor
 * for byte consumption and timing, and apply advances only to output coordinates. */
#if !HOOK_PROVIDER_ENABLED
  #define HOOK_TextObserve(source, family, group, slot)            ((void)0)
  #define HOOK_TEXT_PEN(left, height)                              ((void)0)
  #define HOOK_TextPlace(pen, x, y, glyph, style, palette, source) 0
  #define HOOK_TextNewline(pen)                                    ((void)0)
  #define HOOK_TEXT_X(pen, x)                                      (x)
  #define HOOK_TEXT_Y(pen, y)                                      (y)
  #define HOOK_TextDrawCell(pen, x, y, color, count, text)         UI_TextDraw(x, y, color, count, text)
  #define HOOK_TextDrawRun(pen, color, count, text)                UI_TextDrawGlyphs(color, count, text)
  #define HOOK_TextDrawAnimated(pen, color, text)                  UI_TextDrawGlyph(color, text)
#else
/* A shared offset can name multiple slots. Observe the selector while it is still available. */
PORT_HELPER static inline void HOOK_TextObserve(const u8* source, int family, int group, s16 slot) {
    (void)HOOK_EVENT(HOOK_TEXT_GET, source, family, group, slot, g_GameAreaId);
}

typedef struct HOOK_TextPen {
    s32 left, height;
    s32 dx, dy;
    s32 x, y;
} HOOK_TextPen;

  #define HOOK_TEXT_PEN(left, height)                    \
      HOOK_TextPen  layout = {left, height, 0, 0, 0, 0}; \
      HOOK_TextPen* pen    = &layout
  #define HOOK_TEXT_X(pen, x0) ((pen)->x)
  #define HOOK_TEXT_Y(pen, y0) ((pen)->y)

PORT_HELPER static inline void HOOK_TextNewline(HOOK_TextPen* pen) {
    if (pen != NULL) {
        pen->dx = 0;
    }
}

PORT_HELPER static inline int HOOK_TextPlace(HOOK_TextPen* pen, int x, int y, int glyph, int style, int palette,
                                             const u8* source) {
    if (pen == NULL) {
        return 0;
    }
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

u8*  HOOK_TextDrawRun(HOOK_TextPen* pen, u8 palette, u8 byte_count, u8* text);
void HOOK_TextDrawCell(HOOK_TextPen* pen, s16 x, s16 y, s32 palette, u32 byte_count, u8* text);
void HOOK_TextDrawAnimated(HOOK_TextPen* pen, s32 color, u8* text);
#endif
#endif
