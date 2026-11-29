#include "area148_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F427C */
MATCH void Area_LiftBeamRun(void) {
    SYS_DISPATCH_BYTE(D_801F6160, SELF(Actor)->header.mode);
}
