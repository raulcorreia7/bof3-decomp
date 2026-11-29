#include "area111_13.h"

/* func_801F30EC */
MATCH void Area_RelayPlatformSlideRun(void) {
    SYS_DISPATCH_BYTE(D_801F489C, SELF(Actor)->header.step);
}
