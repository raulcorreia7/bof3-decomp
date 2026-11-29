#include "area174_13.h"

/* func_801F344C */
MATCH void Area_MyriaRoomCellLiftRun(void) {
    SYS_DISPATCH_BYTE(D_801F4FAC + 0x10, SELF(Actor)->header.step);
}
