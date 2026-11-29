#include "area077_14.h"

/* func_801F5608 */
MATCH void Area_LighthouseGlowRun(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x6C, SELF(Actor)->header.step);
}
