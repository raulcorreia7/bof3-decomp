/* plp578: spawned actor turn. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.h"

/* func_801CF868 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnModeHandlers, step, g_Self);
}

/* func_801CF8AC */
#include "overlays/plchar/shared/PlChar_StartSpawnedActorTurn.h"

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.h"

/* func_801CFA30 */
#include "overlays/plchar/shared/PlChar_RunCharacterRouteMode.h"

/* func_801CFA74 */
#include "overlays/plchar/shared/PlChar_RunCharacterMode.h"

Callback g_PlCharMomoRouteStepHandlers[3] = {PlChar_StartTurnMomo, PlChar_RunStepScriptMomo, Actor_EndRoute};

Callback g_PlCharLinkSlotStepHandlers[3] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};

Callback g_PlCharRyuAdultRouteModeHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharWalkInteractModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharNinaAdultRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptNinaAdult, Actor_EndRoute};

Callback g_PlCharSpawnedActorTurnModeHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_RunMomoRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_RunNinaAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_RunLinkSlotMode, PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode};
