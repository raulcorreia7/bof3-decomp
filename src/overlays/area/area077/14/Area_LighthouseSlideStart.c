#include "area077_14.h"

/* func_801F533C */
MATCH void Area_LighthouseSlideStart(void) {
    Actor* work;

    work                   = SP_REF(Actor*, 0x44);
    COORD_INT(work->pos.z) = 800;
    work->header.step += 1;
    Area_LighthouseSlideDraw();
}
