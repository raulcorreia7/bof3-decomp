/* plp247: walk step. */
#include "plp247_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.h"

/* func_801CF04C */
MATCH static void PlChar_RunWalkProbeMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkProbeModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
