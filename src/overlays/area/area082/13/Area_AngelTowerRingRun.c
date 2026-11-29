#include "area082_13.h"

/* func_801F2C04 */
MATCH s32 Area_AngelTowerRingRun(void) {
    SYS_DISPATCH_BYTE(D_801F5734, SELF(Actor)->header.mode);
    if (SELF(Actor)->header.mode != 0) {
        Area_AngelTowerRingDraw();
    }
}
