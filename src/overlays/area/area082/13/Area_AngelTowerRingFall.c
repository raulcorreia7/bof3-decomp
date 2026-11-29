#include "area082_13.h"

/* func_801F2EC8 */
MATCH void Area_AngelTowerRingFall(void) {
    Actor* work = SELF(Actor);

    work->vel.y += 8192;
    work->pos.y.fixed += work->vel.y;
    work->angle.x -= 6;
    if (work->angle.x < 8) {
        work->angle.x = 8;
    }
    SELF(Actor)->angle.y += 6;
    if (--SELF(Actor)->unk_2C == 0) {
        Actor_Clear();
    }
}
