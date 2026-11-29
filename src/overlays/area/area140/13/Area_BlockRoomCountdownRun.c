#include "area140_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F46A0 */
MATCH void Area_BlockRoomCountdownRun(void) {
    SYS_DISPATCH_BYTE(D_801F4AC4, SELF(Actor)->header.mode);
}
