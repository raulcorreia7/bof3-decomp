/* magic055: code that recurs in other battle magic overlays. */
#include "magic055_03.h"

static void BMagic_RingBandDraw(void);

/* func_801EEFFC */
#include "overlays/bmagic/shared/BMagic_RingBand.inc.c"

/* func_801EEFFC */






/* func_801EF240 */
MATCH static void BMagic_RingBandDraw(void) {
    POLY_GT4* prim;
    long      depth;
    long      flag;
    s32       i;
    s32       tpage;
    s32       x;
    s32       y;
    s32       phase;

    BMAGIC_DRAW_RING_BAND(TPAGE_ABR_SUB);
}

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"
