#include "engine/slus/slus.h"

/* func_80151D3C */
/* Runs the shift handler that the choice step selects. */
/* func_80151D3C */
MATCH void UI_MessageChoiceShiftUpdate(void) {
    void (*table[2])(void) = {UI_MessageChoiceShiftBegin, UI_MessageChoiceShiftStep};

    table[g_UIMessageState.choice_step]();
}
