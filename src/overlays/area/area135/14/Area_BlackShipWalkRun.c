#include "area135_14.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4BD4 */
MATCH void Area_BlackShipWalkRun(void) {
    SYS_DISPATCH_BYTE(D_801F6B40, SELF(Actor)->unk_04);
}
