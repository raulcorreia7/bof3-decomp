#include "area197_13.h"

/* func_801F3474 */
MATCH void Area_ChimeraClearDots(void) {
    s32 i;
    s8* p;

    p = (s8*)0x800E5C00u;
    i = 0;
    do {
        *p = 0;
        i += 1;
        p += 0x24;
    } while ((i & HALF_MASK) < 0x80U);
}
