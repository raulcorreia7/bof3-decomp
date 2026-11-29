#include "area119_13.h"

/* func_801F3D4C */
MATCH void Area_HugeSlugColumnStart(void) {
    SELF(Actor)->timer = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
    SELF(Actor)->header.step++;
}
