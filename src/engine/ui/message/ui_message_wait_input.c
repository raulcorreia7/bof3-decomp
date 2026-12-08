#include "engine/slus/slus.h"

/* Draws the wait marker and steps on at a pad press or an advance request. */
/* func_80150F8C */
MATCH void UI_MessageWaitInput(void) {
    if (g_PadStates[0].pressed != 0 || (g_UIMessageState.flags & FRONTEND_FLAG_ADVANCE_REQUEST) != 0) {
        g_UIMessageState.phase = 0;
        g_UIMessageState.step++;
    }
    /* FAKE: retail reads D_8014833A as u8. */
    UI_MessageDrawWaitMarker((g_UIMessageWindow.origin.x + ((*(u8*)D_8014833A) >> 1) - 0xE),
                             (g_UIMessageWindow.cue_counter + (g_UIMessageWindow.text.y + 0xC)));
}
