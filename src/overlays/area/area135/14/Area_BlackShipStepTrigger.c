#include "area135_14.h"

/* func_801F5208 */
MATCH s32 Area_BlackShipStepTrigger(s32 x, s32 y) {
    u8 state;

    state = g_GameCellType;
    if (state != 4 && (u8)(state - 6) >= 2) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneEventFlags, 0xC) == 0) {
        return 0;
    }
    if ((u8)func_801F603C(x, y) == 0) {
        return 0;
    }
    Scene_SetupParty(0);
    return 1;
}
