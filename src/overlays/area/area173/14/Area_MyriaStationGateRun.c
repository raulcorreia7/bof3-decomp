#include "area173_14.h"

/* func_801F4254 */
MATCH void Area_MyriaStationGateRun(void) {
    SYS_DISPATCH_BYTE(D_801F4ED4 + 0x4B4, SELF(Actor)->header.step);
}
