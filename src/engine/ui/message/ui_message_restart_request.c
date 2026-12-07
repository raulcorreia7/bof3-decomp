#include "engine/slus/slus.h"

/* When the owner mode byte the message panel state is 2, marks the shared record byte g_UIMessageStateTimer with 0x10, re-initialises the shared record through UI_MessageStartRequest, and toggles bit 2 of the shared selection word g_UIWindowChannel. */
/* func_8015142C */
MATCH void UI_MessageRestartRequest(void) {
    if (g_UIPanelTasks[0].state == 2) {
        g_UIMessageState.count = 0x10;
        UI_MessageStartRequest();
        g_UIMessageState.flags ^= FRONTEND_FLAG_SELECTION;
    }
}
