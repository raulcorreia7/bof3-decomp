#include "area173_14.h"

/* func_801F3714 */
MATCH void Area_MyriaStationDoorLift(void) {
    s16* slot;

    slot       = &D_1F800038;
    *slot      = -0x180;
    D_1F80003A = 0;
    Area_MyriaStationDoorDrawPart(0);
    *slot = 384;
    Area_MyriaStationDoorDrawPart(1);
    *slot      = 0;
    D_1F80003A = SELF(Actor)->timer << 3;
    Area_MyriaStationDoorDrawPart(2);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 49) {
        SYS_SetFlag(g_SceneEventFlags, 129);
        Area_CellSetPalette(48, 113);
        Actor_Clear();
    }
}
