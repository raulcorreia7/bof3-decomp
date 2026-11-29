#include "area135_14.h"

/* func_801F456C */
MATCH void Area_BlackShipHeldMoveUp(void) {
    if (COORD_INT(SELF(Actor)->pos.y) >= 7 && (g_PadStates[0].held & PADRdown)) {
        SELF(Actor)->direction = FACING_UP;
        g_ScriptState->steps   = 2;
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
        SELF(Actor)->vel.z = 0;
        g_ScriptState->cursor -= 2;
    }
}
