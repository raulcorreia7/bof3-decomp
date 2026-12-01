/* plp257: walk step. */
#include "plp257_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
