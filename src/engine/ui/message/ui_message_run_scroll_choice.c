#include "engine/slus/slus.h"

/* Runs the scrolling choice step that g_UIMessageStep selects from g_UIMessageScrollStateStepHandlers. */
/* func_80151538 */
MATCH void UI_MessageUpdateScrollChoice(void) {
    StepHandlers6 handlers;

    handlers = g_UIMessageScrollStateStepHandlers;
    CALL_GUEST(handlers.steps[g_UIMessageState.step])();
}
