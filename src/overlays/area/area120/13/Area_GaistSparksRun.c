#include "area120_13.h"

/* func_801F2C18 */
MATCH void Area_GaistSparksRun(void) {
    SYS_DISPATCH_BYTE(D_801F43B8 + 0x8, SELF(Actor)->header.mode);
}
