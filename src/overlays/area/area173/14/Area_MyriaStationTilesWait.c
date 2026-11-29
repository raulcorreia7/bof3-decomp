#include "area173_14.h"

/* func_801F2CF0 */
MATCH void Area_MyriaStationTilesWait(void) {
    if (g_AreaSceneMode == 2) {
        SELF(Actor)->header.step++;
    }
}
