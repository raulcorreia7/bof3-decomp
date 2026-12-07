#include "engine/slus/slus.h"

/* Runs the message end step that g_UIMessageStep selects: wait for input, then confirm. */
/* func_80150E48 */
MATCH void UI_MessageUpdateEnd(void) {
    Callback table[2] = {UI_MessageWaitEndInput, UI_MessageConfirmWhenClosed};

    table[g_UIMessageState.step]();
}
