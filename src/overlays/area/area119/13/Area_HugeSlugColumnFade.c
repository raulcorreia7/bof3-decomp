#include "area119_13.h"

/* func_801F3E94 */
MATCH void Area_HugeSlugColumnFade(void) {
    Area_HugeSlugDrawColumn(SELF(Actor)->timer >> 2);
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer < 8) {
        Actor_Clear();
    }
}
