#include "area082_13.h"

/* func_801F2D30 */
MATCH void Area_AngelTowerRingRise(void) {
    Actor* work;
    u16    timer;

    work         = SELF(Actor);
    work->unk_2C = timer = work->unk_2C - 1;
    work->pos.z.fixed += TO_COORD(64);
    work->angle.x -= 6;
    work->angle.y += 6;
    if (timer == 0) {
        work->unk_2C = 0x18;
        work->header.mode++;
    }
}
