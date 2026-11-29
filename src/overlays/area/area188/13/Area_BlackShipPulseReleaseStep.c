#include "area188_13.h"

/* func_801F3148 */
MATCH void Area_BlackShipPulseReleaseStep(void) {
    Area_DrawFadeQuad();
    if (g_ScriptVars[0] == 4) {
        Actor_Clear();
    }
}
