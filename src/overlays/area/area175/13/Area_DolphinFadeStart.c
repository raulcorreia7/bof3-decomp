#include "area175_13.h"

/* func_801F3228 */
MATCH void Area_DolphinFadeStart(void) {
    Actor* work;

    SELF(Actor)->timer       = 16;
    SELF(Actor)->header.mode = 1;
    work                     = SELF(Actor);
    work->tint.bytes.rgb.b   = 0;
    work->tint.bytes.rgb.g   = 0;
    work->tint.bytes.rgb.r   = 0;
}
