#include "engine/slus/slus.h"

/* copies the six-entry table at g_UIMessageChoiceModeRoutines to the stack and dispatches
 * the entry selected by the selection byte g_UIMessageChoiceMode.
 */
/* func_801518F4 */
MATCH void UI_MessageDispatchChoiceMode(void) {
    MessageChoiceStepRoutines handlers;

    handlers = g_UIMessageChoiceModeRoutines;
    handlers.steps[g_UIMessageChoiceMode]();
}
