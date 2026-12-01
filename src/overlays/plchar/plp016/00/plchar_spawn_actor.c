/* plp016: spawn actor. */
#include "plp016_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

MATCH void PlChar_RunNinaRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

MATCH void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.h"

MATCH void PlChar_RunPecoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPecoRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnPeco.h"
