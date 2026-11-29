#include "area082_13.h"

/* func_801F4A90 */
MATCH void Area_AngelTowerSkyWaitDim(void) {
    if (*g_ScriptVars == 0x26) {
        Area_AngelTowerShadePalette(0x40);
        D_8014933A = 0;
        Area_DrawGradient(-1);
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
    }
}
