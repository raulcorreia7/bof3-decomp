#include "area118_13.h"

/* func_801F36B4 */
MATCH void Area_FactoryGateRaise(void) {
    u16 count;

    count                 = SELF(Actor)->screen_y + 0x20;
    SELF(Actor)->screen_y = count;
    if ((s16)count >= 0) {
        Area_FactoryGateWait();
        if (SELF(Actor)->header.step == 2) {
            return;
        }
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
        }
        SELF(Actor)->header.step = 1;
    }
    Area_FactoryDrawGate(0);
}
