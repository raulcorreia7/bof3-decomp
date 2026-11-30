#include "engine/slus/slus.h"

/* Runs the scrolling choice step that g_UIMessageStep selects from g_UIMessageScrollStateStepHandlers. */
MATCH void UI_MessageRunScrollChoice(void) {
    StepHandlers6 handlers;

    handlers = g_UIMessageScrollStateStepHandlers;
    handlers.steps[g_UIMessageStep]();
}
