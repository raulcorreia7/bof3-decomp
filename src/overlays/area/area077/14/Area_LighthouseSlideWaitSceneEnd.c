#include "area077_14.h"

/* func_801F541C */
MATCH void Area_LighthouseSlideWaitSceneEnd(void) {
    if (g_AreaSceneMode == 0) {
        SELF(Actor)->header.step++;
    }
    Area_LighthouseSlideDraw();
}
