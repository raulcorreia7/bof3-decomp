#include "area082_13.h"

/* func_801F2D90 */
MATCH void Area_AngelTowerRingShrink(void) {
    u16 remaining;

    remaining           = SELF(Actor)->unk_2C - 1;
    SELF(Actor)->unk_2C = remaining;
    SELF(Actor)->angle.x += 3;
    SELF(Actor)->angle.y -= 3;
    if (!(remaining & HALF_MASK)) {
        SELF(Actor)->unk_2C = 0x10;
        SELF(Actor)->header.mode += 1;
    }
}
