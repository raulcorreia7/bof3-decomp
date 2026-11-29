#include "area119_13.h"

/* func_801F3B40 */
MATCH void Area_HugeSlugSpawnStart(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->timer        = 1;
        SELF(Actor)->param.unk_0B = 0;
        SELF(Actor)->header.step++;
    }
}
