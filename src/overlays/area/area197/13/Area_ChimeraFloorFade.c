#include "area197_13.h"

/* func_801F36F0 */
MATCH void Area_ChimeraFloorFade(void) {
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 16) {
        Actor_Clear();
    }
    Area_ChimeraDrawFloor(0x80 - (SELF(Actor)->timer << 3), SELF(Actor)->timer << 3);
}
