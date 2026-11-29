#include "area143_13.h"

/* Script condition: g_GameCellType is 1, the high halves of x and y fall in
 * 0x37..0x39 and 0x64..0x66, and g_Game.members[0].facing is 0, 6 or 7; the match clears the
 * first script variable and calls Scene_SetupParty(0). */
MATCH s32 func_801F3D78(s32 x, s32 y) {
    if (g_GameCellType == 1 && (FIX_INT(x) - 55) < 3U) {
        if ((FIX_INT(y) - 100) < 3U && (g_Game.members[0].facing == FACING_UP_LEFT || (g_Game.members[0].facing - 6) < 2U)) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0);
            return 1;
        }
    }
    return 0;
}
