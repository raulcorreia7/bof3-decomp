#include "area135_14.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3A78 */
MATCH void Area_BlackShipGateRun(void) {
    SYS_DISPATCH_BYTE(D_801F6258, SELF(Actor)->header.step);
}
