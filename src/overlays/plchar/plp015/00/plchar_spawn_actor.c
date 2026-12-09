/* plp015: spawn actor. */
#include "plp015_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF12C */
MATCH void PlChar_UpdateNinaRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharNinaRouteStepHandlers, step, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CF338 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

/* func_801CF37C */
MATCH void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801CF500 */
MATCH void PlChar_UpdateMomoRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharMomoRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnMomo.inc.c"
