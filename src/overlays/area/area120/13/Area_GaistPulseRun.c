#include "area120_13.h"

/* func_801F3A38 */
MATCH void Area_GaistPulseRun(void) {
    SYS_DISPATCH_BYTE(D_801F43B8 + 0x30, SELF(Actor)->header.step);
}
