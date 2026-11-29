#include "area120_13.h"

/* func_801F2D40 */
MATCH void Area_GaistSparksWait(void) {
    Area_GaistRunSparks();
    if (g_ScriptVars[0] == 0x11) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x03));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SELF(Actor)->unk_06 = 2;
        SELF(Actor)->header.mode++;
    }
}
