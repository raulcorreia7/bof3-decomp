#include "area167_13.h"

/* func_801F3764 */
MATCH void Area_MyriaWorkersCueFlagRun(void) {
    SYS_DISPATCH_BYTE(D_801F4A68 + 0x48, SELF(Actor)->header.step);
}
