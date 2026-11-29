#include "engine/game/00/game_00.h"

/* func_801C57B4 */
MATCH void Actor_Move(void) {
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
}
