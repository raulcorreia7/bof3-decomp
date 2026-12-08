#include "engine/slus/slus.h"

/* Runs the page step that g_UIMessageStep selects: wait for input, then the phase ticker. */
/* func_80150F3C */
MATCH void UI_MessageUpdatePage(void) {
    Callback table[2] = {UI_MessageWaitInput, UI_MessagePhaseEnd};

    table[g_UIMessageState.step]();
}
