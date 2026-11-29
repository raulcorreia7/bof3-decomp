#include "area135_14.h"

/* func_801F3B28 */
MATCH void Area_BlackShipGateWaitOpen(void) {
    g_AreaSceneMode = 1;
    if (SYS_TestFlag(g_SceneEventFlags, 42) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SELF(Actor)->header.step++;
    }
}
