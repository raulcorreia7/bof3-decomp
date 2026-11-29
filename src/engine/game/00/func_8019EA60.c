#include "game_00.h"

MATCH void func_8019EA60(void) {
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
    if ((SELF(Actor)->header.flags & ACTOR_FLAG_OFFSCREEN) != 0) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}
