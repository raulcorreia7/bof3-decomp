#include "engine/slus/slus.h"

/* Copies the eight-entry table at g_UIMessageStateStepHandlers to the stack and dispatches the entry selected by the selection byte g_UIMessageState. */
/* func_801507BC */
MATCH void UI_MessageDispatchState(void) {
    StepHandlers8 handlers;

    handlers = g_UIMessageStateStepHandlers;
    CALL_GUEST(handlers.steps[g_UIMessageState.state])();
}
