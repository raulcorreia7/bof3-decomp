#include "area098_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3E20 */
MATCH void Area_DeisMoteRun(void) {
    SYS_DISPATCH_BYTE(D_801F5FAC, SELF(Actor)->header.mode);
}
