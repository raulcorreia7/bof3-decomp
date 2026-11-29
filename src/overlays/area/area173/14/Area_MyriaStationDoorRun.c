#include "area173_14.h"

/* func_801F3380 */
MATCH void Area_MyriaStationDoorRun(void) {
    SYS_DISPATCH_BYTE(D_801F4ED4 + 0x20, SELF(Actor)->header.step);
}
