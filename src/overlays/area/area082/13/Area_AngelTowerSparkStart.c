#include "area082_13.h"

/* func_801F336C */
MATCH void Area_AngelTowerSparkStart(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->screen_x    = 256;
    actor->screen_y    = 0;
    actor->unk_32      = 24;
    actor->header.mode = actor->header.mode + 1;
}
