#include "area077_14.h"

/* func_801F5464 */
MATCH void Area_LighthouseSlideBack(void) {
    Actor* work = SELF(Actor);

    work->pos.y.fixed -= 0x2000;
    COORD_INT(work->pos.z) -= 16;
    if (work->pos.y.fixed == TO_COORD(52)) {
        work->header.step = 1;
    }
    Area_LighthouseSlideDraw();
}
