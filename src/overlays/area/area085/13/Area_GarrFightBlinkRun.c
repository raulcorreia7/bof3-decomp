#include "area085_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F309C */
MATCH void Area_GarrFightBlinkRun(void) {
    SYS_DISPATCH_BYTE(D_801F3D40, SELF(Actor)->header.mode);
}
