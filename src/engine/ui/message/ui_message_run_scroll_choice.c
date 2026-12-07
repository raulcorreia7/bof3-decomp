#include "engine/slus/slus.h"

/* Runs the scrolling choice step that g_UIMessageStep selects from g_UIMessageScrollStateStepHandlers. */
/* func_80151538 */
MATCH void UI_MessageUpdateScrollChoice(void) {
    UIMessageScrollStepHandlers handlers;

    handlers = g_UIMessageScrollStateStepHandlers;
    handlers.steps[g_UIMessageState.step]();
}
