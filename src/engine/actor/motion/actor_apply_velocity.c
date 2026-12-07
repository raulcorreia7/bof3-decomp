#include "engine/slus/slus.h"

/* Integrates the positive velocity components at +0xC/+0x10 into the work record's +0x34/+0x38 coordinates. */
/* func_8015C9CC */
MATCH void Actor_ApplyVelocity(void) {
    s32 velocity;

    velocity = SELF(Actor)->vel.x;
    if (velocity > 0) {
        SELF(Actor)->pos.x.fixed += velocity;
    }
    SELF(Actor)->pos.x.fixed &= -0x8000;
    velocity = SELF(Actor)->vel.y;
    if (velocity > 0) {
        SELF(Actor)->pos.y.fixed += velocity;
    }
    SELF(Actor)->pos.y.fixed &= -0x8000;
}
