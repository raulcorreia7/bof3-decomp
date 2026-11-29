#include "area140_13.h"

/* func_801F38C4 */
MATCH void Area_BlockRoomLiftLower(void) {
    s16 z;

    z                             = (u16)COORD_INT(SELF(Actor)->pos.z) - 0x10;
    COORD_INT(SELF(Actor)->pos.z) = z;
    if ((z << 16) <= 0) {
        Area_CellClearPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step = 1;
    }
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}
