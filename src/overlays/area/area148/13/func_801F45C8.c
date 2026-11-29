#include "area148_13.h"

MATCH void func_801F45C8(void) {
    SELF(Actor)->vel.x = g_FacingOffsets[SELF(Actor)->direction].x << 1;
    SELF(Actor)->vel.y = g_FacingOffsets[SELF(Actor)->direction].y << 1;
}
