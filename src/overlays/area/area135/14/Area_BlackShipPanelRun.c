#include "area135_14.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F344C */
MATCH void Area_BlackShipPanelRun(void) {
    SYS_DISPATCH_BYTE(D_801F6218, SELF(Actor)->header.mode);
}
