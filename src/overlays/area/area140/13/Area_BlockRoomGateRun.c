#include "area140_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C34 */
MATCH void Area_BlockRoomGateRun(void) {
    SYS_DISPATCH_BYTE(D_801F47C4, SELF(Actor)->header.step);
}
