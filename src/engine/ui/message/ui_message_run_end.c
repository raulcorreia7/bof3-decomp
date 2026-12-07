#include "engine/slus/slus.h"

/* Runs the message end step that g_UIMessageStep selects: wait for input, then confirm. */
/* func_80150E48 */
MATCH void UI_MessageUpdateEnd(void) {
    void (*table[2])(void) = {UI_MessageWaitEndInput, UI_MessageConfirmWhenClosed};

    table[g_UIMessageState.step]();
}
