#include "area120_13.h"

/* func_801F3DF0 */
MATCH void Area_GaistPulseStep(void) {
    Actor* t;
    FAKE_REG(u32, timer, "v1");
    FAKE_REG(s32, a, "a0");
    s32 v;

    SELF(Actor)->timer++;
    t     = SELF(Actor);
    timer = t->timer;
    a     = 8;
    v     = a - timer;
    if (v < 0) {
        v = -v;
    }
    a = a - v;
    if (timer >= 0x10) {
        t->timer                 = 0;
        SELF(Actor)->header.step = 2;
    }
    Area_GaistDrawPulse(0x80, 0x40, 1, -a << 4);
}
