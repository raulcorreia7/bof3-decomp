#include "area111_13.h"

/* func_801F31F0 */
MATCH void Area_RelayPlatformSlideMove(void) {
    FIELD(s16, g_Self, 0x30u) += 4;
    if (FIELD(s16, g_Self, 0x30u) >= 0x100) {
        Actor_Clear();
    }
    Area_RelayPlatformDrawSlide();
}
