#include "engine/slus/slus.h"

/* Runs the box end step that g_UIMessageStep selects: tick the timer, then confirm. */
/* func_80151844 */
MATCH void UI_MessageUpdateBoxEnd(void) {
    Callback table[2] = {UI_MessageTickBoxEnd, UI_MessageConfirmWhenClosed};

    table[g_UIMessageState.step]();
}
