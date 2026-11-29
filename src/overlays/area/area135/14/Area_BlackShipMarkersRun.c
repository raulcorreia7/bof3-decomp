#include "area135_14.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3064 */
MATCH void Area_BlackShipMarkersRun(void) {
    SYS_DISPATCH_BYTE(D_801F6200, SELF(Actor)->header.mode);
}
