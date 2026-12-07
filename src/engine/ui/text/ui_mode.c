/* The UI mode set, wait and local dispatch. */
#include "engine/slus/slus.h"
#include "common/copy.h"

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

/* Snapshots the 21-entry local-mode callback table at g_UIModeLocals to the stack and dispatches the entry selected by the current game-UI local mode. */
/* func_8014ED6C */
MATCH void UI_ModeDispatchLocal(void) {
    Cpy16*       dest;
    const Cpy16* src;
    const Cpy16* end;
    u32          callbacks[21];

    dest = (Cpy16*)callbacks;
    src  = (const Cpy16*)g_UIModeLocals;
    end  = src + 5;
    do {
        *dest = *src;
        src++;
        dest++;
    } while (src != end);
    *(u32*)(dest) = src->w[0];

    ((Callback)callbacks[g_UIModeLocal])();
}
