#include "engine/slus/slus.h"

/* Runs the choice step that g_UIMessageStep selects from g_UIMessageChoiceStateStepHandlers. */
/* func_801510DC */
MATCH void UI_MessageRunChoice(void) {
    StepHandlers8 handlers;

    handlers = g_UIMessageChoiceStateStepHandlers;
    CALL_GUEST(handlers.steps[g_UIMessageState.step])();
}
