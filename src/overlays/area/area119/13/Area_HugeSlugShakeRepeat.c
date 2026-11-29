#include "area119_13.h"

/* func_801F2E50 */
MATCH void Area_HugeSlugShakeRepeat(void) {
    if (g_ScriptVars[0] == 0x28) {
        Actor_Clear();
    } else {
        SELF(Actor)->header.mode = 0;
    }
}
