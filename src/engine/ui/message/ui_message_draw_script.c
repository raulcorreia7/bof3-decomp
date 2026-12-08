#include "engine/slus/slus.h"

#define MS_DELTA(from, to) ((s32)DECOMP_OFFSETOF(MessageState, to) - (s32)DECOMP_OFFSETOF(MessageState, from))

/* Walks the message script at g_UIMessageScript, drawing each glyph through func_8014F800 until D_801490B9 characters were drawn. */
/* func_80150470 */
MATCH void UI_MessageDrawScript(void) {
    u8*  p;
    u8*  saved;
    u8*  base;
    u16* cursor;
    u8*  state;
    u8   flags;
    u8   count;
    u8   color;
    u8   drawn;

    flags                    = 0;
    saved                    = NULL;
    count                    = 0;
    drawn                    = 0;
    base                     = (u8*)&g_UIMessageState.entry;
    p                        = *(u8**)base;
    g_UIMessageWindow.text.x = g_UIMessageWindow.origin.x;
    g_UIMessageWindow.text.y = g_UIMessageWindow.origin.y;
    color                    = 0;
    if (g_UIMessageState.index != 0) {
        cursor = (u16*)(base + MS_DELTA(entry, window.text.x));
        state  = base + MS_DELTA(entry, flags);
        do {
            if (flags & 0x1) {
                if (--count == 0) {
                    p = saved + 1;
                    flags &= 0xFE;
                }
            }
            switch (*p) {
                case STRING_SE:
                case STRING_BOX:
                case STRING_STYLE:
                case STRING_CHOICE:
                    p++;
                    break;
                case STRING_END:
                    if (flags & 0x1) {
                        p = saved++;
                        flags &= 0xFE;
                    }
                    break;
                case STRING_NEWLINE:
                    cursor[0] = cursor[2];
                    cursor[1] += 0xE;
                    break;
                case STRING_VAR:
                    flags |= 1;
                    p++;
                    saved = p;
                    count = 33;
                    p     = (u8*)&D_801490D7 + (*p << 5);
                    break;
                case STRING_GOTO:
                    flags |= 1;
                    saved = p;
                    count = 6;
                    p     = (u8*)&D_80144967 + g_CharSlot[g_Game.members[0].chr.character_id] * PARTY_RECORD_STRIDE;
                    break;
                case STRING_INSERT:
                    flags |= 1;
                    p++;
                    saved = p;
                    count = 6;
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
                    count = 17;
                    {
                        u8 index;

                        index = *p;
                        p     = MEM_PTR(u8, D_80010004 + SLUS_LOAD_ADDRESS);
                        p += *(u16*)((index << 1) + (uptr)p);
                    }
                    break;
                case STRING_PAGE:
                case STRING_NOP:
                case STRING_GAP:
                case STRING_STYLE_ALT:
                case STRING_WAIT:
                case STRING_BOXEND:
                    break;
                case STRING_OFFSET:
                    flags |= 0x20;
                    break;
                case STRING_CURSOR:
                    flags &= 0xDF;
                    break;
                default:
                    if (*p == STRING_BACKSPACE && cursor[0] == cursor[2]) {
                        cursor[0] -= 8;
                    }
                    /* The flagged path offsets the state cursor by its deltas; the other reads the cursor signed and its palette from the byte before it. */
                    if (flags & 0x20) {
                        if (*(volatile u16*)state & FRONTEND_FLAG_REQUEST_PENDING) {
                            UI_TextDrawGlyph(color, p);
                        } else {
                            UI_TextDraw(
                                *(u16*)(state + MS_DELTA(flags, window.text.x)) + (s8)state[MS_DELTA(flags, dx)],
                                *(u16*)(state + MS_DELTA(flags, window.text.y)) + (s8)state[MS_DELTA(flags, dy)],
                                (color + state[MS_DELTA(flags, phase)] * 0x10) & BYTE_MASK, 1, p);
                        }
                    } else {
                        UI_TextDraw(((s16*)cursor)[0], ((s16*)cursor)[1],
                                    (color + ((u8*)cursor)[MS_DELTA(window.text.x, phase)] * 0x10) & BYTE_MASK, 1, p);
                    }
                    if (*p == STRING_SKIP || *p == STRING_SKIP_ALT || *p == STRING_NUM) {
                        p++;
                    }
                    drawn++;
                    cursor[0] += 8;
                    break;
            }
            p++;
        } while (g_UIMessageState.index != (drawn & BYTE_MASK));
    }
}
