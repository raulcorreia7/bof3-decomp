#include "area135_14.h"

/* func_801F460C */
MATCH void Area_BlackShipHeldMoveLeft(void) {
    if (COORD_INT(SELF(Actor)->pos.x) >= 6 && (g_PadStates[0].held & PADRdown)) {
        SELF(Actor)->direction = FACING_LEFT;
        g_ScriptState->steps   = 2;
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
        SELF(Actor)->vel.z = 0;
        g_ScriptState->cursor -= 2;
    }
}
