#include "area100_13.h"

MATCH s32 func_801F3A6C(s32 x, s32 y) {
    if (g_GameCellType == 3 && SYS_TestFlag(g_SceneEventFlags, 51) != 0 && (u32)(FIX_INT(x) - 69) < 3) {
        if ((u32)(FIX_INT(y) - 51) < 3 && (g_Game.members[0].facing == FACING_UP_LEFT || (u32)(g_Game.members[0].facing - 6) < 2)) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0);
            return 1;
        }
    }
    return 0;
}
