/* plp247: walk step. */
#include "plp247_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.h"

/* func_801CF04C */
MATCH void PlChar_RunStep5(void) {
    SYS_DISPATCH_TASK(D_801CFB28, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
