#include "engine/slus/slus.h"

/* Copies the six-entry table at g_UIMessageChoiceModeHandlers to the stack and dispatches the entry selected by the selection byte g_UIMessageChoiceMode. */
/* func_801518F4 */
MATCH void UI_MessageDispatchChoiceMode(void) {
    ModeHandlers6 handlers;

    handlers = g_UIMessageChoiceModeHandlers;
    CALL_GUEST(handlers.modes[g_UIMessageState.choice_mode])();
}
