/* plp278: one object of the overlay link; its role is not known yet. */
#include "plp278_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH void func_801CEE30(void) {
    SYS_DISPATCH_TASK(D_801CFCD4, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
