#include "area175_13.h"

/* func_801F31E4 */
MATCH void Area_DolphinFadeRun(void) {
    SYS_DISPATCH_BYTE(D_801F45EC + 0xC, SELF(Actor)->header.mode);
}
