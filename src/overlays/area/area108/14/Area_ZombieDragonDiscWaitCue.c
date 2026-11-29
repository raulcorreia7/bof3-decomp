#include "area108_14.h"

/* func_801F3A14 */
MATCH void Area_ZombieDragonDiscWaitCue(void) {
    if (g_ScriptVars[0] == 0x2B) {
        SELF(Actor)->timer       = 16;
        SELF(Actor)->header.mode = 5;
    }
    Area_DrawScreenTint();
    Area_ZombieDragonRefreshSprites();
}
