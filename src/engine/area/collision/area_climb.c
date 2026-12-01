#include "engine/game/00/game_00.h"

MATCH void Area_Climb(void) {
    Callback handler = g_AreaClimbStepHandlers[SELF(Actor)->header.step];
    handler();
}
