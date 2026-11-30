#include "engine/slus/slus.h"

/* Integrates the positive velocity components at +0xC/+0x10 into the work record's +0x34/+0x38 coordinates. */
MATCH void Actor_ApplyVelocity(void) {
    s32 value;

    value = SELF(Actor)->vel.x;
    if (value > 0) {
        SELF(Actor)->pos.x.fixed += value;
    }
    SELF(Actor)->pos.x.fixed &= -0x8000;
    value = SELF(Actor)->vel.y;
    if (value > 0) {
        SELF(Actor)->pos.y.fixed += value;
    }
    SELF(Actor)->pos.y.fixed &= -0x8000;
}
