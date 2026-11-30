#include "area099_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2E58 */
MATCH void Area_HopRun(void) {
    SYS_DISPATCH_BYTE(D_801F49A0, SELF(Actor)->unk_04);
}
