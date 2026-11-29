#include "area173_14.h"

/* func_801F38AC */
MATCH void Area_MyriaStationDoorClose(void) {
    s16* slot;
    u8   x;
    u8   mode;

    slot       = &D_1F800038;
    x          = SELF(Actor)->timer;
    D_1F80003A = 0;
    *slot      = -(x * 4);
    Area_MyriaStationDoorDrawPart(0);
    *slot = SELF(Actor)->timer * 4;
    Area_MyriaStationDoorDrawPart(1);
    *slot      = 0;
    D_1F80003A = 0x180;
    Area_MyriaStationDoorDrawPart(2);
    mode = SELF(Actor)->timer;
    if (mode != 0) {
        SELF(Actor)->timer = mode - 1;
    }
}
