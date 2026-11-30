/* magic055: code that recurs in other battle magic overlays. */
#include "magic055_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/bmagic/shared/BMagic_RingBandUpdate.h"

/* func_801EEFFC */

#include "overlays/bmagic/shared/BMagic_RingBandWait.h"

#include "overlays/bmagic/shared/BMagic_RingBandShrink.h"

#include "overlays/bmagic/shared/BMagic_RingBandEnd.h"

#include "overlays/bmagic/shared/func_801EF1B8.h"

#include "overlays/bmagic/shared/BMagic_RingBandDraw.h"

/* func_801EF240 */
MATCH void BMagic_RingBandDraw(void) {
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

#include "overlays/bmagic/shared/Effect_SetActorMatrix.h"
