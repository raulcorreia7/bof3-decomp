/* plp478: walk step. */
#include "plp478_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.h"

/* func_801CE854 */
MATCH static void PlChar_RunWalkProbeMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkProbeModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
