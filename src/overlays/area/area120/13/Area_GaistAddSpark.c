#include "area120_13.h"

/* func_801F3630 */
MATCH void Area_GaistAddSpark(void) {
    u8* p;
    u16 i;

    p = MEM_PTR(u8, AREA_WORK);
    for (i = 0; i < AREA_EFFECT_COUNT; i++) {
        if (p[0] == 0) {
            p[0] = 1;
            p[2] = 0;
            p[3] = D_801F43E4;
            D_801F43E4 ^= 1;
            return;
        }
        p += AREA_EFFECT_STRIDE;
    }
}
