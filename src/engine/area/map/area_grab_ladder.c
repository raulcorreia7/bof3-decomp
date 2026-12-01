#include "engine/game/00/game_00.h"

MATCH void Area_GrabLadder(void) {
    Area_ClimbStartGrab();
    SELF(Actor)->header.step = 2;
}
