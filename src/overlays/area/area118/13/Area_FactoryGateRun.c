#include "area118_13.h"

/* func_801F3014 */
MATCH void Area_FactoryGateRun(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x50, SELF(Actor)->header.step);
}
