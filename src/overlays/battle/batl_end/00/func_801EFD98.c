#include "batl_end_00.h"

extern ModeRoutines6 D_801EEC28;

MATCH void func_801EFD98(void) {
    ModeRoutines6 handlers = D_801EEC28;

    handlers.modes[g_UIPanelCurrent->mode]();
}
