#include "area135_14.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4ED4 */
MATCH void Area_BlackShipSpawnRun(void) {
    SYS_DISPATCH_BYTE(D_801F6B6C, SELF(Actor)->unk_04);
}
