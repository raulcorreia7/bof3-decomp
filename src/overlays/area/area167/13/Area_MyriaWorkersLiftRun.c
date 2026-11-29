#include "area167_13.h"

/* func_801F2C88 */
MATCH void Area_MyriaWorkersLiftRun(void) {
    SYS_DISPATCH_BYTE(D_801F4A68 + 0x20, SELF(Actor)->header.step);
}
