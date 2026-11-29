#include "area168_13.h"

/* func_801F2DB4 */
MATCH void Area_MainHallBeamUnblock(void) {
    u8 i;

    for (i = 0; i < 6; i++) {
        Area_CellSetCode(16, D_801F4B30[i], 0);
    }
    Actor_Clear();
}
