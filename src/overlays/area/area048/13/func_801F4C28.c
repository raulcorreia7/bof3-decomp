#include "area048_13.h"

MATCH s32 func_801F4C28(s32 x, s32 y) {
    if (FIX_INT(x) == 0x17 && (u32)(FIX_INT(y) - 0xD) < 2) {
        g_SceneEventState.mode      = 3;
        g_SceneEventState.selection = 0;
        Game_SetScriptActive();
    }

    if (FIX_INT(y) == 6 || y == 360448) {
        if ((u32)(FIX_INT(x) - 0xC) < 2) {
            g_SceneEventState.mode      = 3;
            g_SceneEventState.selection = 1;
            Game_SetScriptActive();
        }
    }

    if (FIX_INT(y) == 0xB || y == 688128) {
        if ((u32)(FIX_INT(x) - 0x13) < 2) {
            g_SceneEventState.mode      = 3;
            g_SceneEventState.selection = 2;
            Game_SetScriptActive();
        }
    }
    return 0;
}
