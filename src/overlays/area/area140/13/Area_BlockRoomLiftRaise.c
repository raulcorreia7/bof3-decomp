#include "area140_13.h"

/* func_801F34F4 */
MATCH void Area_BlockRoomLiftRaise(void) {
    s16 height;

    height                        = (u16)COORD_INT(SELF(Actor)->pos.z) + 0x10;
    COORD_INT(SELF(Actor)->pos.z) = height;
    if (height >= 128) {
        Area_CellSetPalette((s32)COORD_INT(SELF(Actor)->pos.x), (s32)COORD_INT(SELF(Actor)->pos.y));
        Area_CellClearPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step += 1;
    }
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}
