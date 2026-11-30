/* plp278: walk step. */
#include "plp278_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CEE30 */
MATCH void PlChar_RunWalkProbeMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkProbeModeStepRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
