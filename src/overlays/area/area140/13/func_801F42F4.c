#include "area140_13.h"

MATCH s32 func_801F42F4(s32 entry_x, s32 entry_y) {
    if (g_GameCellType == 0 && SYS_TestFlag(g_SceneEventFlags, 102)) {
        if (entry_x != TO_COORD(85) + COORD_HALF) {
            return 0;
        }
        if (FIX_INT(entry_y) >= 10 && FIX_INT(entry_y) <= 11) {
            Game_SetScriptActive();
            g_SceneEventState.step = 5;
        }
    }
    return 0;
}
