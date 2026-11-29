#include "area085_13.h"

/* func_801F2C04 */
MATCH s32 Area_GarrFightFlashRun(void) {
    SYS_DISPATCH_BYTE(D_801F3D2C, SELF(Actor)->header.mode);
}
