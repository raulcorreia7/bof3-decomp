#include "area141_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3838 */
MATCH void Area_RyuDreamRunShadeUp(void) {
    SYS_DISPATCH_BYTE(D_801F4DCC, SELF(Actor)->unk_04);
}
