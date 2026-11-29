#include "area082_13.h"

/* func_801F4AFC */
MATCH void Area_AngelTowerSkyUndim(void) {
    Actor* actor;

    Area_AngelTowerShadePalette(0x80);
    actor              = SELF(Actor);
    D_8014933A         = 1;
    actor->header.step = actor->header.step + 1;
}
