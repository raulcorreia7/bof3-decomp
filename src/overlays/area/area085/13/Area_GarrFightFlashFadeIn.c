#include "area085_13.h"

/* func_801F2CB4 */
MATCH void Area_GarrFightFlashFadeIn(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.bytes.rgb.r += 4;
        SELF(Actor)->tint.bytes.rgb.g += 4;
        SELF(Actor)->tint.bytes.rgb.b += 4;
    } else {
        SELF(Actor)->timer       = 12;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}
