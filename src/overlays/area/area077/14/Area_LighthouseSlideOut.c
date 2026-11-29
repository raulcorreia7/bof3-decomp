#include "area077_14.h"

/* func_801F53BC */
MATCH void Area_LighthouseSlideOut(void) {
    Actor* work = SELF(Actor);

    work->pos.y.fixed += 0x2000;
    COORD_INT(work->pos.z) += 16;
    if (work->pos.y.fixed == TO_COORD(53)) {
        work->header.step++;
    }
    Area_LighthouseSlideDraw();
}
