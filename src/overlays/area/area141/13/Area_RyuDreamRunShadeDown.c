#include "area141_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3688 */
MATCH void Area_RyuDreamRunShadeDown(void) {
    SYS_DISPATCH_BYTE(D_801F4DC4, SELF(Actor)->unk_04);
}
