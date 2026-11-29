#include "area135_14.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4D88 */
MATCH void Area_BlackShipLiftRun(void) {
    SYS_DISPATCH_BYTE(D_801F6B48, SELF(Actor)->unk_04);
}
