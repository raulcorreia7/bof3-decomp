/* plp478: one object of the overlay link; its role is not known yet. */
#include "plp478_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.h"

MATCH void func_801CE854(void) {
    SYS_DISPATCH_TASK(D_801CF6F0, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
