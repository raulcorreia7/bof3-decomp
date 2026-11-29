#include "battle_15.h"

MATCH void func_800B138C(void) {
    StepRoutines3 handlers;

    handlers = D_80096A34;
    handlers.steps[g_UIPanelCurrent->state]();
}
