#include "area088_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F512C */
MATCH void Area_RunModeRoutine(void) {
    SYS_DISPATCH_BYTE(D_801F6270, SELF(Actor)->header.mode);
}
