#include "engine/slus/slus.h"

/* Copies the six-entry table at g_UIMessageChoiceModeHandlers to the stack and dispatches the entry selected by the selection byte g_UIMessageChoiceMode. */
/* func_801518F4 */
MATCH void UI_MessageDispatchChoiceMode(void) {
    UIMessageChoiceModeHandlers handlers;

    handlers = g_UIMessageChoiceModeHandlers;
    handlers.modes[g_UIMessageState.choice_mode]();
}
