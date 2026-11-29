#include "area082_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3B5C */
MATCH void Area_AngelTowerSpinRun(void) {
    SYS_DISPATCH_BYTE(D_801F576C, SELF(Actor)->header.step);
}
