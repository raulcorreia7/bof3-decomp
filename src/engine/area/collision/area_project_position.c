#include "engine/game/00/game_00.h"

/* func_801C71C4 */
MATCH u16* Area_ProjectPosition(u16* out, s32 pos_x, s32 pos_y, s32 view_height) {
    SVECTOR input;
    VECTOR  projection;

    setVector(&input, (pos_x >> 9) - AREA_CELL_ORIGIN, (pos_y >> 9) - AREA_CELL_ORIGIN, (-(view_height >> 0x10) / 2));
    RotTransPers(&input, &projection.vx, &projection.vz, &projection.pad);
    memcpy(out, &projection.vx, sizeof(projection.vx));
    return out;
}
