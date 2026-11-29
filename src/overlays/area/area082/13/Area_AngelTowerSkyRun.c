#include "area082_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F49D4 */
MATCH void Area_AngelTowerSkyRun(void) {
    SYS_DISPATCH_BYTE(D_801F57D0, SELF(Actor)->header.step);
}
