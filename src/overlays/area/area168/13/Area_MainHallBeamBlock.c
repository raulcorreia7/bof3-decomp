#include "area168_13.h"

/* func_801F2C7C */
MATCH void Area_MainHallBeamBlock(void) {
    u8 i;

    for (i = 0; i < 6; i++) {
        func_801A4BC0(16, D_801F4B30[i], 0x89);
    }
    SELF(Actor)->header.mode = 1;
}
