#include "area135_14.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F49A8 */
MATCH void Area_BlackShipQueueRun(void) {
    SYS_DISPATCH_BYTE(D_801F6B34, SELF(Actor)->unk_04);
}
