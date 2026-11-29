#include "area172_13.h"

/* func_801F33AC */
MATCH void Area_TeepoBurstRun(void) {
    SYS_DISPATCH_BYTE(D_801F507C + 0x2C, SELF(Actor)->header.mode);
}
