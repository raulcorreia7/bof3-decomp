#include "area077_14.h"

/* func_801F5374 */
MATCH void Area_LighthouseSlideWaitScene(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step++;
    }
    Area_LighthouseSlideDraw();
}
