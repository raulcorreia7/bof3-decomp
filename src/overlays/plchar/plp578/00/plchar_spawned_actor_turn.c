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

/* D_801CFAB8 */
Callback g_PlCharMomoRouteStepHandlers[3] = {PlChar_StartTurnMomo, PlChar_RunStepScriptMomo, Actor_EndRoute};

/* D_801CFAC4 */
Callback g_PlCharLinkSlotStepHandlers[3] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};

/* D_801CFAD0 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CFADC */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

/* D_801CFAE8 */
Callback g_PlCharNinaAdultRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptNinaAdult, Actor_EndRoute};

/* D_801CFAF4 */
Callback g_PlCharSpawnedActorTurnStepHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
/* D_801CFAFC */
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_UpdateMomoRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                    PlChar_UpdateNinaAdultRouteMode};
/* D_801CFB08 */
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_UpdateLinkSlotMode, PlChar_RunWalkInteractMode,
                                                    PlChar_RunSpawnedActorTurnMode};
