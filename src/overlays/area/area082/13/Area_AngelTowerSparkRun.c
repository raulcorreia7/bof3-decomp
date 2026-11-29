#include "area082_13.h"

/* func_801F3304 */
MATCH void Area_AngelTowerSparkRun(void) {
    D_801F5750[SELF(Actor)->header.mode]();
    if (SELF(Actor)->header.mode != 0) {
        Area_AngelTowerSparkDraw();
    }
}
