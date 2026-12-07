#include "engine/slus/slus.h"

/* The flag word is reached through the non-volatile MessageState view; the volatile g_UIWindowChannel spelling changes the load/store sequence. */
/* Once the choice panel is closed, ends the message when no request is pending, else steps on. */
/* func_801517AC */
MATCH void UI_MessageWaitChoiceClosed(void) {
    if (g_UIPanelTasks[1].state == 4) {
        if (g_UIMessageState.request == MESSAGE_NONE) {
            g_UIMessageState.state = 2;
            g_UIMessageState.step  = 0;
            g_UIMessageState.flags |= FRONTEND_FLAG_MODE_LATCH;
            return;
        }
        g_UIMessageState.step += 1;
    }
}
