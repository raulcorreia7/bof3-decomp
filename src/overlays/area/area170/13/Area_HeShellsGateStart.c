#include "area170_13.h"

/* func_801F453C */
MATCH void Area_HeShellsGateStart(void) {
    SELF(Actor)->screen_y = 0;
    SELF(Actor)->header.step++;
    Area_HeShellsDrawGate(0);
}
