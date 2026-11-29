#include "area077_14.h"

/* func_801F56C4 */
MATCH void Area_LighthouseGlowWait(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 7) != 0) {
        SELF(Actor)->header.step++;
    }
}
