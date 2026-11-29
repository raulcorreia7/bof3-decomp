#include "area119_13.h"

/* func_801F2CE0 */
MATCH void Area_HugeSlugShakeHoldY(void) {
    u8* work;
    u8  value;

    work    = SELF(u8);
    value   = work[9];
    work[9] = value + 0xFF;
    if (value == 0) {
        SELF(Actor)->header.mode = 3;
    }
}
