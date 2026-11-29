#include "area082_13.h"

/* func_801F4A18 */
MATCH s32 Area_AngelTowerSkyStart(void) {
    s32    x_offset = TO_COORD(35) + COORD_HALF;
    s32    y_offset = TO_COORD(27) + COORD_HALF;
    Actor* work     = SELF(Actor);
    s32    x;
    s32    y;
    u8     state;

    work->pos.z.fixed = -0x4C0;
    x                 = work->vel.x;
    y                 = work->vel.y;
    state             = work->header.step + 1;
    work->vel.z       = 340000;
    work->unk_32      = 0;
    work->screen_y    = 96;
    work->vel.y       = 0;
    work->vel.x       = 0;
    work->pos.x.fixed = ((x + x_offset) >> 9) - 0x4000;
    work->pos.y.fixed = ((y + y_offset) >> 9) - 0x4000;
    work->header.step = state;
}
