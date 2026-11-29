#include "area119_13.h"

/* func_801F2C48 */
MATCH void Area_PickRandomMode(void) {
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = D_801F45C4[RANDOM_MASK(7)];
}
