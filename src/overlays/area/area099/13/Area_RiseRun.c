#include "area099_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2D68 */
MATCH void Area_RiseRun(void) {
    SYS_DISPATCH_BYTE(D_801F4988, SELF(Actor)->unk_04);
}
