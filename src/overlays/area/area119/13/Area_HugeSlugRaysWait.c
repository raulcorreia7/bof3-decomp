#include "area119_13.h"

/* func_801F35D0 */
MATCH void Area_HugeSlugRaysWait(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step += 1;
    }
}
