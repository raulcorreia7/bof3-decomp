#include "area082_13.h"

MATCH void func_801F2C6C(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->unk_2C      = 0x20;
    actor->angle.x     = 0;
    actor->angle.y     = 0;
    actor->angle.z     = 0;
    actor->header.mode = actor->header.mode + 1;
}
