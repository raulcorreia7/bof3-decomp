#include "area140_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F32DC */
MATCH void Area_BlockRoomLiftRun(void) {
    SYS_DISPATCH_BYTE(D_801F47DC, SELF(Actor)->header.step);
}
