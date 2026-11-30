/* plp257: walk step. */
#include "plp257_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CF42C */
MATCH static void PlChar_RunWalkProbeMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkProbeModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
