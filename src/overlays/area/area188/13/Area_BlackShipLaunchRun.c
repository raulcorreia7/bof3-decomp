#include "area188_13.h"

/* func_801F32C0 */
MATCH void Area_BlackShipLaunchRun(void) {
    SYS_DISPATCH_BYTE(D_801F4E04, SELF(Actor)->header.mode);
}
