#include "area085_13.h"

/* func_801F2E2C */
MATCH void Area_GarrFightFlashCount(void) {
    u8 step;

    SELF(Actor)->header.step++;
    step = SELF(Actor)->header.step;
    if (step != 5) {
        SELF(Actor)->header.mode = (step & 0x1) + 1;
    } else {
        g_ScriptVars[0]++;
        SELF(Actor)->header.mode = 4;
    }
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}
