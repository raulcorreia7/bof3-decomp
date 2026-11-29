#include "area119_13.h"

/* func_801F3E18 */
MATCH void Area_HugeSlugColumnHold(void) {
    Area_HugeSlugDrawColumn(7);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 31U) {
        SELF(Actor)->timer = 31;
        SELF(Actor)->header.step += 1;
    }
}
