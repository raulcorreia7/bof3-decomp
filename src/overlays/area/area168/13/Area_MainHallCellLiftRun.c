#include "area168_13.h"

/* func_801F33E0 */
MATCH void Area_MainHallCellLiftRun(void) {
    SYS_DISPATCH_BYTE(D_801F4B2C + 0x5C, SELF(Actor)->header.step);
}
