#include "area118_13.h"

/* func_801F3748 */
MATCH void Area_FactoryGateClosed(void) {
    if (SYS_TestFlag(D_80144ED0, SELF(Actor)->param.unk_0B)) {
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)]                                                                         = 0xA1;
        (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + (SELF(Actor)->direction == FACING_UP_LEFT)) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction] = 0xA1;
        SELF(Actor)->header.step                                                                                                                                                          = 1;
    }
    Area_FactoryDrawGate(1);
}
