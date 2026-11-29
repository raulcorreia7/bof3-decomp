#include "area120_13.h"

/* func_801F2DE4 */
MATCH void Area_GaistTilesRun(void) {
    SYS_DISPATCH_BYTE(D_801F43B8 + 0x18, SELF(Actor)->header.mode);
}
