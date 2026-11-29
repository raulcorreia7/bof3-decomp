#include "area140_13.h"

/* func_801F2FEC */
MATCH void Area_BlockRoomGateWaitFlag(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 84) != 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        }
        SELF(Actor)->header.step = 2;
    }
    Area_BlockRoomDrawGate();
}
