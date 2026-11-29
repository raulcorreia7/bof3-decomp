#include "area173_14.h"

/* func_801F33C4 */
MATCH void Area_MyriaStationDoorStart(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 129)) {
        SELF(Actor)->header.step = 6;
    } else {
        g_AreaSceneMode = 3;
        SELF(Actor)->header.step++;
    }
}
