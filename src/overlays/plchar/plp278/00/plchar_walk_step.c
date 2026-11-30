/* plp278: walk step. */
#include "plp278_00.h"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CEE30 */
MATCH static void PlChar_RunWalkProbeMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkProbeModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
