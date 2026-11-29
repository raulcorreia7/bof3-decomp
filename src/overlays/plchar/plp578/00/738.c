/* plp578: one object of the overlay link; its role is not known yet. */
#include "plp578_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH void func_801CEC34(void) {
    SYS_DISPATCH_TASK(D_801CFADC, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
