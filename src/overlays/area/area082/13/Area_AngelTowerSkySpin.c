#include "area082_13.h"

/* func_801F5124 */
MATCH void Area_AngelTowerSkySpin(void) {
    D_8014933A = 0;
    Area_DrawGradient(0x10001805);
    SELF(Actor)->unk_32 = (SELF(Actor)->unk_32 - SELF(Actor)->vel.z / 10000) & 0xFFD;
    Area_AngelTowerSpinDrawImage();
    if (*g_ScriptVars == 0x3A) {
        SELF(Actor)->header.step++;
    }
}
