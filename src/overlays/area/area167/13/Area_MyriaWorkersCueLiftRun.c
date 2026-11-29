#include "area167_13.h"

/* func_801F35E0 */
MATCH void Area_MyriaWorkersCueLiftRun(void) {
    SYS_DISPATCH_BYTE(D_801F4A68 + 0x38, SELF(Actor)->header.step);
}
