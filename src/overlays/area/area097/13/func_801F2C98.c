#include "area097_13.h"

MATCH s32 func_801F2C98(s32 x, s32 y) {
    u8 facing = g_Game.members[0].facing;

    if (y <= TO_COORD(58) && (FIX_INT(x) - 48) < 3U) {
        if ((facing < 2U || facing == FACING_UP_RIGHT) && Item_VitalHas(VITAL_ITEM_GUILD_LETTER) == 0) {
            g_ScriptVars[3]        = 1;
            g_SceneEventState.mode = 0xD;
            g_SceneEventState.step = 0;
            return 1;
        }
        return 0;
    }
    return 0;
}
