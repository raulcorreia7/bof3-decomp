#include "area173_14.h"

/* func_801F3B94 */
MATCH void Area_MyriaStationPanelRun(void) {
    SYS_DISPATCH_BYTE(D_801F4ED4 + 0x41C, SELF(Actor)->header.step);
}
