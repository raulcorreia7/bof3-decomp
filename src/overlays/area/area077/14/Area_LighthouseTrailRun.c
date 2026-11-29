#include "area077_14.h"

/* func_801F3C74 */
MATCH void Area_LighthouseTrailRun(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x10, SELF(Actor)->header.mode);
}
