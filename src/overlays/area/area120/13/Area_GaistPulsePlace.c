#include "area120_13.h"

/* func_801F3A7C */
MATCH void Area_GaistPulsePlace(void) {
    s16 index;

    index                    = SELF(Actor)->pos.x.part.integer;
    SELF(Actor)->pos.x.fixed = D_801F4404[index * 2] << 16;
    SELF(Actor)->pos.y.fixed = D_801F4405[index * 2] << 16;
    SELF(Actor)->vel.x       = (s32)(D_801EB748 + index * 0x118);
    SELF(Actor)->timer       = 0;
    SELF(Actor)->unk_0A      = 0;
    SELF(Actor)->header.step += 1;
    Area_GaistDrawPulse(0x80, 0x40, 1, 0);
}
