#include "engine/slus/slus.h"

/* FAKE: barrier holds the handler-pointer stores after the ra spill so the prologue store stays in the second slot. */
/* func_80151A98 */
/* Runs the ramp handler that the choice step selects, then counts the choice timer down unless it is 0xFFFF. */
/* func_80151A98 */
MATCH void UI_MessageChoiceRampUpdate(void) {
    StepHandlers2 table = {{UI_MessageChoiceRampBegin, UI_MessageChoiceRampStep}};

    table.steps[g_UIMessageState.choice_step]();
    if (g_UIMessageState.choice_timer != 0xFFFFu) {
        g_UIMessageState.choice_timer -= 1;
    }
}
