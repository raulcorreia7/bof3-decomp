#include "area117_13.h"

/* func_801F2C60 */
MATCH void Area_FactoryEntranceGateStart(void) {
    s16 screen_y;

    SELF(Actor)->screen_y = 0;
    if (!SYS_TestFlag(D_80144ED0, 0xC)) {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 21 + 1] = 0x50;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 22 + 1] = 0x50;
        SELF(Actor)->header.step                         = 5;
    } else {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 21 + 1] = 0xA1;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 22 + 1] = 0xA1;
        SELF(Actor)->header.step += 1;
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) <= COORD_HALF) {
            if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(21)) <= TO_COORD(1) || abs(g_Game.members[0].pos.y.fixed - TO_COORD(22)) <= TO_COORD(1)) {
                screen_y                 = -0x100;
                SELF(Actor)->screen_y    = screen_y;
                SELF(Actor)->header.step = 3;
            }
        }
    }
    Area_FactoryEntranceDrawGate();
}
