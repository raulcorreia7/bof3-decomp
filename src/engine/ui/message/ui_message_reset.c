#include "engine/slus/slus.h"

/* Resets the front-end selection state: clears the area request handshake, keeps only the pending bit of the flags word, consumes one byte from a type-12 resource stream, then requests menu 0 mode 0 and arms the front-end entry. */
/* func_80150304 */
MATCH void UI_MessageReset(void) {
    u8* base;
    u8* cursor;
    u8  value;
    u8* stream;

#ifdef AVOID_UB
    /* Retail addresses g_UIMessageState.state (-4) through &g_UIMessageState.flags. */
    g_UIMessageState.state = 0;
#else
    base = (u8*)&g_UIMessageState.flags;
    /* FAKE: opaque base keeps one register for the -4..0x2A record accesses (match.h operand fake-match helper). */
    FAKE_OPAQUE(base);
    base[-4] = 0;
#endif
    g_UIMessageState.step         = 0;
    g_UIMessageState.choice_mode  = 0;
    g_UIMessageState.choice_step  = 0;
    *D_801490BA                   = 0;
    *D_801490BB                   = 0;
    g_UIMessageState.choice_timer = 0;
    stream                        = g_UIMessageState.cursor;
#ifdef AVOID_UB
    /* Retail reads cursor (+0xC) and writes g_UIPanelPlacement (+0x2A) via &g_UIMessageState.flags past MessageState. */
    g_UIMessageState.flags &= 0x40;
    if (*stream == 0xC) {
        value                   = *(stream + 1);
        g_UIMessageState.cursor = stream + 2;
        g_UIPanelPlacement      = value;
    } else {
        g_UIPanelPlacement = 0;
    }
#else
    *(u16*)base &= 0x40;
    if (*stream == 0xC) {
        cursor              = *(u8**)(base + 0xC);
        *(u8**)(base + 0xC) = cursor + 1;
        value               = cursor[1];
        *(u8**)(base + 0xC) = cursor + 2;
        base[0x2A]          = value;
    } else {
        g_UIPanelPlacement = 0;
    }
#endif
    g_UIMessageState.count        = 0;
    g_UIMessageState.index        = 0;
    g_UIMessageWindow.cue_counter = 0;
    g_UIMessageState.phase        = 0;
    UI_PanelOpenTask(0U, 0U);
    g_UIPanelTasks[0].layer = 2;
}
