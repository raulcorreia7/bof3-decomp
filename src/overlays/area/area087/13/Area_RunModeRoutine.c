#include "area087_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F45FC */
MATCH void Area_RunModeRoutine(void) {
    SYS_DISPATCH_BYTE(D_801F5804, SELF(Actor)->header.mode);
}
