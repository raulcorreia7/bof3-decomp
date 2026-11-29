#include "area189_13.h"

/* func_801F54B0 */
MATCH void Area_DesertMapStartMove(void) {
    s32 ground;

    SELF(Actor)->timer = 8;
    SELF(Actor)->vel.x = D_801F6308[SELF(Actor)->direction].x * 2;
    SELF(Actor)->vel.y = D_801F6308[SELF(Actor)->direction].y * 2;
    ground             = func_801F4A04(SELF(Actor)->pos.x.fixed + SELF(Actor)->vel.x * SELF(Actor)->timer, SELF(Actor)->pos.y.fixed + SELF(Actor)->vel.y * SELF(Actor)->timer);
    SELF(Actor)->vel.z = (TO_COORD(ground) - SELF(Actor)->pos.z.fixed) / SELF(Actor)->timer;
}
