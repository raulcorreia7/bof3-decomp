#include "area082_13.h"

/* func_801F2CF0 */
MATCH void Area_AngelTowerRingWait(void) {
    u16    timer;
    Actor* actor;

    actor         = SELF(Actor);
    timer         = actor->unk_2C - 1;
    actor->unk_2C = timer;
    if (!(timer & HALF_MASK)) {
        actor->unk_2C      = 12;
        actor->header.mode = actor->header.mode + 1;
    }
}
