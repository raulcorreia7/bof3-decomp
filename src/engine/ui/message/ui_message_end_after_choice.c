#include "engine/slus/slus.h"

/* Once the choice panel is closed, closes the message panel, sets the end state at its confirm step and sets FRONTEND_FLAG_MODE_LATCH. */
/* func_80151480 */
MATCH void UI_MessageEndAfterChoice(void) {
    volatile u16* window_flags;

    if (g_UIPanelTasks[1].state == 4) {
        g_UIPanelTasks[0].state = 4;
        g_UIMessageState.state  = 2;
        g_UIMessageState.step   = 1;
        window_flags            = &g_UIWindowChannel;
        *window_flags |= FRONTEND_FLAG_MODE_LATCH;
    }
}
