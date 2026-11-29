#include "area135_14.h"

/* func_801F3BF4 */
MATCH void Area_BlackShipGateWaitClose(void) {
    g_AreaSceneMode = 2;
    if (SYS_TestFlag(g_SceneEventFlags, 42) == 0) {
        Area_CellSetPalette(39, 47);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SELF(Actor)->header.step++;
    }
}
