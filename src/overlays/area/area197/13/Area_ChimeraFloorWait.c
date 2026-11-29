#include "area197_13.h"

/* func_801F368C */
MATCH void Area_ChimeraFloorWait(void) {
    if (SYS_TestFlag(g_SceneFlagRows[SCENARIO_DESERT_OF_DEATH], 14)) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
    Area_ChimeraDrawFloor(0x80, 0);
}
