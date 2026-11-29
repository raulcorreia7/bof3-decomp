#include "area077_14.h"

/* func_801F3CB8 */
MATCH void Area_LighthouseTrailStart(void) {
    WorldPos_Copy(&SELF(Actor)->pos, &D_80146954);
    SELF(Actor)->vel.x = 180;
    Area_LighthouseTrailClear();
    SELF(Actor)->header.mode++;
}
