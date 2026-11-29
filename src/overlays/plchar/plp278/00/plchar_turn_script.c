/* plp278: plchar turn script. */
#include "plp278_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

MATCH void func_801CE404(void) {
    D_801CFCB4[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnGarr.h"
