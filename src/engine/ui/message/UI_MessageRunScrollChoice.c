#include "engine/slus/slus.h"

/* Runs the scrolling choice step that g_UIMessageStep selects from g_UIMessageScrollStateStepRoutines. */
MATCH void UI_MessageRunScrollChoice(void) {
    MessageChoiceStepRoutines handlers;

    handlers = g_UIMessageScrollStateStepRoutines;
    handlers.steps[g_UIMessageStep]();
}
