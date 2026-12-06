/* plp012: spawn actor. */
#include "plp012_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CF12C */
MATCH void PlChar_UpdateNinaRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CF338 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

/* func_801CF37C */
MATCH void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.h"

/* func_801CF500 */
MATCH void PlChar_UpdateGarrRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharGarrRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnGarr.h"
