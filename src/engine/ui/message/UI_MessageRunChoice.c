#include "engine/slus/slus.h"

/* Runs the choice step that g_UIMessageStep selects from g_UIMessageChoiceStateStepRoutines. */
MATCH void UI_MessageRunChoice(void) {
    MessageStateStepRoutines handlers;

    handlers = g_UIMessageChoiceStateStepRoutines;
    handlers.steps[g_UIMessageStep]();
}
