#include "area144_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
MATCH s32 Area_DragnierPanesRun(void) {
    SYS_DISPATCH_BYTE(D_801F3E68, SELF(Actor)->header.mode);
}
