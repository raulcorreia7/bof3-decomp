#include "area172_13.h"

/* func_801F2FF0 */
MATCH void Area_TeepoRingRun(void) {
    SYS_DISPATCH_BYTE(D_801F507C + 0x14, SELF(Actor)->header.mode);
}
