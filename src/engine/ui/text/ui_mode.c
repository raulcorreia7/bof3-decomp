/* The UI mode set, wait and local dispatch. */
#include "engine/slus/slus.h"

/* Stores one frontend-local mode and installs the matching callback. */
/* func_8014ECAC */
MATCH void UI_ModeSet(u16 local_mode) {
    if (WINDOW_EFFECT_BUSY()) {
        return;
    }
    g_SysThreads[2].tail.screen_effect.mode = local_mode & BYTE_MASK;
    SYS_ThreadRegister(2, UI_ModeDispatchLocal);
}

/* func_8014ECEC */
MATCH void UI_ModeSetWait(u16 local_mode) {
    u16* busy;

    busy = &g_SysThreads[2].state;
    if (*busy != 0) {
        return;
    }
    g_SysThreads[2].tail.screen_effect.mode = local_mode & BYTE_MASK;
    SYS_ThreadRegister(2, UI_ModeDispatchLocal);
    if (*busy != 0) {
        do {
            SYS_ThreadWait(1);
        } while (WINDOW_EFFECT_BUSY());
    }
}

typedef struct UIModeLocalHandlers {
    Callback handlers[21];
} UIModeLocalHandlers;

/* Snapshots the 21-entry local-mode callback table at g_UIModeLocals to the stack and dispatches the entry selected by the current game-UI local mode. */
/* func_8014ED6C */
MATCH void UI_ModeDispatchLocal(void) {
    UIModeLocalHandlers table;

    table = *(const UIModeLocalHandlers*)g_UIModeLocals;
    table.handlers[g_UIModeLocal]();
}
