#include "area118_13.h"

/* func_801F2C04 */
MATCH s32 Area_FactoryClockRun(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x8, SELF(Actor)->header.mode);
}
