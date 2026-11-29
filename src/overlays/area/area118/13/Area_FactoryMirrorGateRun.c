#include "area118_13.h"

/* func_801F3C10 */
MATCH void Area_FactoryMirrorGateRun(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x68, SELF(Actor)->header.step);
}
