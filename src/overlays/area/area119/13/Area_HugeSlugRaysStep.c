#include "area119_13.h"

/* func_801F3608 */
MATCH void Area_HugeSlugRaysStep(void) {
    u8  frame = SELF(Actor)->timer;
    s32 level = 0x80;

    if (frame < 0x20) {
        level = frame * 4;
    }
    if (frame >= 0x59) {
        level = 0x80 - (frame - 0x58) * 4;
    }
    if (frame >= 0x78) {
        Actor_Clear();
    }
    Area_HugeSlugDrawRays(level);
    SELF(Actor)->timer++;
}
