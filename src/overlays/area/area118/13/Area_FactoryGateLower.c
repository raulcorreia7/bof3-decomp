#include "area118_13.h"

/* func_801F3534 */
MATCH void Area_FactoryGateLower(void) {
    SELF(Actor)->screen_y -= 0x20;
    if (SELF(Actor)->screen_y < -0xFF) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawGate(0);
}
