/* plp016: spawn actor. */
#include "plp016_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CF12C */
MATCH static void PlChar_RunNinaRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CF338 */
MATCH static void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

/* func_801CF37C */
MATCH static void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.h"

/* func_801CF500 */
MATCH static void PlChar_RunPecoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPecoRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnPeco.h"
