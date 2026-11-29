#include "area077_14.h"

/* func_801F52F8 */
MATCH void Area_LighthouseSlideRun(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x58, SELF(Actor)->header.step);
}
