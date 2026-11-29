#include "area077_14.h"

/* func_801F3E04 */
MATCH void Area_LighthouseScatterRun(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x18, SELF(Actor)->header.mode);
}
