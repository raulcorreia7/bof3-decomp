#include "area188_13.h"

/* func_801F2EEC */
MATCH void Area_BlackShipPulseRun(void) {
    SYS_DISPATCH_BYTE(D_801F4DF4, SELF(Actor)->header.mode);
}
