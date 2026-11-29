#include "area100_13.h"

/* func_801F2C7C */
MATCH void Area_DispatchMode_801F2C7C(void) {
    SYS_DISPATCH_BYTE(D_801F407C, SELF(Actor)->header.mode);
}
