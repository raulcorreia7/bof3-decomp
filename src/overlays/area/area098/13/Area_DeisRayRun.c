#include "area098_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F34FC */
MATCH void Area_DeisRayRun(void) {
    SYS_DISPATCH_BYTE(D_801F5F7C, SELF(Actor)->header.mode);
}
