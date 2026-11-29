#include "battle_15.h"

MATCH void func_800B0180(void) {
    ModeRoutines5 handlers;

    handlers = D_800969E4;
    handlers.modes[g_UIPanelCurrent->mode]();
}
