/* The window line and the text draw at a position. */
#include "engine/slus/slus.h"

/* Draws one flat-coloured line into the current primitive: sets the rgb byte, writes both corner points, then appends the 0x10-byte primitive to ordering table 1. */
/* func_8015A2B0 */
MATCH void UI_WindowDrawLine(s16 start_x, s16 start_y, s16 end_x, s16 end_y, u8 gray) {
    LINE_F2* primitive;
    u8       color;
    s16      x0;
    s16      y0;
    s16      x1;
    s16      y1;

    primitive = (LINE_F2*)g_GfxPrimCursor;
    color     = gray;
    x0        = start_x;
    y0        = start_y;
    x1        = end_x;
    y1        = end_y;
    SetLineF2(primitive);
    setRGB0(primitive, color, color, color);
    setXY2(primitive, x0, y0, x1, y1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Draws the text described by a control stream and returns the byte after its terminator. */
MATCH u8* UI_TextDrawAt(s32 x, s32 y, u8* text) {
    u8* saved;
    u8  flags;
    u8  count;
    u8  color;
    s32 column;
    u8  code;
    u8* p;
    s32 left;
    s32 row;

    p      = text;
    left   = x;
    row    = y;
    flags  = 0;
    saved  = NULL;
    count  = 0;
    color  = 0;
    column = left;
    for (;;) {
        switch (*p) {
            case STRING_END:
                if (flags & 0x1) {
                    flags &= 0xFE;
                    p = saved++;
                    break;
                }
                flags &= 0xFE;
                return p + 1;
            case STRING_NEWLINE:
                column = left;
                row += 13;
                break;
            case STRING_VAR:
                flags |= 1;
                p++;
                saved = p;
                count = 32;
                p     = (u8*)&D_801490D7 + (*p << 5);
                break;
            case STRING_GOTO:
                flags |= 1;
                saved = p;
                p     = (u8*)&g_Game + 0x73;
                count = 5;
                break;
            case STRING_INSERT:
                flags |= 1;
                x = left;
                p++;
                saved = p;
                count = 5;
                p     = (u8*)&D_80144967 + *p * PARTY_RECORD_STRIDE;
                break;
            case STRING_COLOR:
                p++;
                color = *p;
                break;
            case STRING_NOCOLOR:
                color = 0;
                break;
            case STRING_LINK:
                flags |= 1;
                p++;
                saved = p;
                count = 16;
                {
                    u8   index;
                    u16* offsets;

                    index   = *p;
                    p       = (u8*)(D_80010004 + SLUS_LOAD_ADDRESS);
                    offsets = (u16*)((index << 1) + (u32)p);
                    p += offsets[0];
                }
                break;
            case STRING_NOP:
                break;
            default:
                UI_TextDraw(column, row, color, 1, p);
                code = *p;
                if ((code == STRING_SKIP) || (code == STRING_SKIP_ALT) || (code == STRING_NUM)) {
                    p++;
                }
                if (flags & 0x1) {
                    if (--count == 0) {
                        p = saved;
                        flags &= 0xFE;
                    }
                }
                column += 8;
                break;
        }
        p++;
    }
}
