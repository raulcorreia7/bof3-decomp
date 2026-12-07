#include "engine/slus/slus.h"

/* func_80151D3C */
/* Runs the shift handler that the choice step selects. */
/* func_80151D3C */
MATCH void UI_MessageChoiceShiftUpdate(void) {
    Callback table[2] = {UI_MessageChoiceShiftBegin, UI_MessageChoiceShiftStep};

    table[g_UIMessageState.choice_step]();
}
