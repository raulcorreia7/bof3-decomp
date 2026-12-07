/* plp578: spawned actor turn. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801CF868 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

/* func_801CF8AC */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_StartSpawnedActorTurn.inc.c"

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801CFA30 */
/* func_801CFA74 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFA74 */

Callback g_PlCharMomoRouteStepHandlers[3] = {PlChar_StartTurnMomo, PlChar_RunStepScriptMomo, Actor_EndRoute};

Callback g_PlCharLinkSlotStepHandlers[3] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};

Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharNinaAdultRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptNinaAdult, Actor_EndRoute};

Callback g_PlCharSpawnedActorTurnStepHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_UpdateMomoRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_RunNinaAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_UpdateLinkSlotMode, PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode};
