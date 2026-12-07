#include "engine/slus/slus.h"

/* Runs the page step that g_UIMessageStep selects: wait for input, then the phase ticker. */
/* func_80150F3C */
MATCH void UI_MessageUpdatePage(void) {
    void (*table[2])(void) = {UI_MessageWaitInput, func_8015102C};

    table[g_UIMessageState.step]();
}
