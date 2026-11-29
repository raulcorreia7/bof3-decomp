#include "area106_13.h"

/* func_801F2C8C */
MATCH void Area_TidalCavesInnerRingStart(void) {
    Actor* actor;

    actor           = SELF(Actor);
    g_AreaSceneMode = 2;
    actor->header.step++;
}
