/* plp678: spawned actor turn. */
#include "plp678_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801D0314 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

/* func_801D0358 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_StartSpawnedActorTurn.inc.c"

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801D04DC */
/* func_801D0520 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0520 */

/* D_801D0564 */
Callback g_PlCharPecoRouteStepHandlers[3]         = {PlChar_StartTurn, PlChar_RunStepScript, PlChar_RunAnimation};
/* D_801D0570 */
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
/* D_801D0578 */
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction,
                                                     PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
                                                     PlChar_ClearSlotRefIfUnused};
/* D_801D058C */
Callback g_PlCharFacingTurnSubStepHandlers[3] = {func_801CEF64, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

/* D_801D0598 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

/* D_801D05A4 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

/* D_801D05B0 */
Callback g_PlCharNinaAdultRouteStepHandlers[3] = {PlChar_StartTurnNinaAdult, PlChar_RunStepScriptNinaAdult,
                                                  Actor_EndRoute};

/* D_801D05BC */
Callback g_PlCharSpawnedActorTurnStepHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
/* D_801D05C4 */
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_UpdatePecoRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                    PlChar_UpdateNinaAdultRouteMode};
/* D_801D05D0 */
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_RunPersonalActionMode, PlChar_RunWalkInteractMode,
                                                    PlChar_RunSpawnedActorTurnMode};
