/* magic074: code that recurs in other battle magic overlays. */
#include "magic074_03.h"

/* func_801F03D4 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0440 */
MATCH void BMagic_VigorEffectClear(void) {
    D_801F20DC->header.flags = 0;
    D_801F20DC->header.mode  = 0;
    D_801F20DC->header.step  = 0;
    D_801F20DC->unk_03       = 0;
    D_801F20DC->unk_04       = 0;
}
