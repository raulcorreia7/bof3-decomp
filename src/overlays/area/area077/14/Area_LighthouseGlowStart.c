#include "area077_14.h"

/* func_801F564C */
MATCH void Area_LighthouseGlowStart(void) {
    SELF(Actor)->timer = 0;
    if (SYS_TestFlag(g_SceneEventFlags, 7)) {
        SELF(Actor)->header.step = 3;
    } else {
        Area_PaletteCopyRow(3, 0, 3, 3);
        SELF(Actor)->header.step++;
    }
}
