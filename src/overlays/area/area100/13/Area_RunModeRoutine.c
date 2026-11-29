#include "area100_13.h"

/* func_801F2C30 */
MATCH void Area_RunModeRoutine(void) {
    SYS_DISPATCH_BYTE(D_801F407C, SELF(Actor)->header.mode);
}
