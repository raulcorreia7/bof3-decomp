#include "area117_13.h"

/* func_801F2F5C */
MATCH void Area_FactoryEntranceGateOpen(void) {
    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) > TO_COORD_HALF(1)) {
        goto set;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x15)) <= TO_COORD_HALF(1)) {
        goto done;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x16)) <= TO_COORD_HALF(1)) {
        goto done;
    }
set:
    SELF(Actor)->header.step = 4;
done:
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step = 3;
    }
    Area_FactoryEntranceDrawGate();
}
