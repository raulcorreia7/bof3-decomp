#include "area082_13.h"

/* func_801F3408 */
MATCH void Area_AngelTowerSparkEmit(void) {
    if (g_FrameCount & 1) {
        Area_AddSpark();
    }
    Area_StepSparks();
    if (*g_ScriptVars == 0x29) {
        SELF(Actor)->header.mode++;
    }
}
