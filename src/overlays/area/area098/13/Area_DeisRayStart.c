#include "area098_13.h"

/* func_801F3540 */
MATCH void Area_DeisRayStart(void) {
    Area_DeisClearRays();
    SELF(Actor)->timer  = 255;
    SELF(Actor)->unk_0A = 0;
    SELF(Actor)->unk_06 = 16;
    SELF(Actor)->header.mode++;
    SND_SEPlay(516);
}
