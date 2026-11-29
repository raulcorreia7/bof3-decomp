#include "area118_13.h"

/* func_801F410C */
MATCH void Area_FactoryWallRun(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x80, SELF(Actor)->header.step);
}
