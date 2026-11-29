#include "area117_13.h"

/* func_801F2E08 */
MATCH void Area_FactoryEntranceGateWait(void) {
    if (g_AreaSceneMode != 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        SELF(Actor)->header.step = 2;
    }

    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x15)) <= TO_COORD(1) || abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x16)) <= TO_COORD(1)) {
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
            }
            SELF(Actor)->header.step = 2;
        }
    }

    Area_FactoryEntranceDrawGate();
}
