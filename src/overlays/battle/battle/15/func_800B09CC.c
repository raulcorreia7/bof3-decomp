#include "battle_15.h"

MATCH void func_800B09CC(void) {
    StepRoutines3 handlers;

    handlers = D_80096A08;
    handlers.steps[g_UIPanelCurrent->state]();
}
