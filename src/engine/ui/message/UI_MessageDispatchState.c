#include "engine/slus/slus.h"

/* copies the eight-entry table at g_UIMessageStateStepRoutines to the stack and
 * dispatches the entry selected by the selection byte g_UIMessageState.
 */
/* func_801507BC */
MATCH void UI_MessageDispatchState(void) {
    StepRoutines8 handlers;

    handlers = g_UIMessageStateStepRoutines;
    handlers.steps[g_UIMessageState.state]();
}
