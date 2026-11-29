#include "area111_13.h"

/* func_801F319C */
MATCH void Area_RelayPlatformSlideWaitFlag(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 40)) {
        SELF(Actor)->header.step++;
    }
    Area_RelayPlatformDrawSlide();
}
