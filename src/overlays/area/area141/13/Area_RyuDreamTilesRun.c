#include "area141_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2CE8 */
MATCH void Area_RyuDreamTilesRun(void) {
    SYS_DISPATCH_BYTE(D_801F47E8, SELF(Actor)->header.step);
}
