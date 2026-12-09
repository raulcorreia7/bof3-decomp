/* plp678: spawned actor turn. */
#include "plp678_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801D0314 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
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
GuestCallback g_PlCharPecoRouteStepHandlers[3]      = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                       GUEST_CELL(PlChar_RunAnimation)};
/* D_801D0570 */
GuestCallback g_PlCharPersonalActionStepHandlers[2] = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                       GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801D0578 */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(PlChar_FaceFreeDirection), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801D058C */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {GUEST_CELL(func_801CEF64), GUEST_CELL(PlChar_ReleaseSpawnedActor),
                                                      GUEST_CELL(PlChar_ClearModeIfUnused)};

/* D_801D0598 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_RunStepScriptRyuAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801D05A4 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};

/* D_801D05B0 */
GuestCallback g_PlCharNinaAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartTurnNinaAdult), GUEST_CELL(PlChar_RunStepScriptNinaAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801D05BC */
GuestCallback g_PlCharSpawnedActorTurnStepHandlers[2] = {GUEST_CELL(PlChar_StartSpawnedActorTurn),
                                                         GUEST_CELL(PlChar_ClearModeIfSlotFree)};
/* D_801D05C4 */
GuestCallback g_PlCharRouteModeHandlers[3]            = {GUEST_CELL(PlChar_UpdatePecoRouteMode),
                                                         GUEST_CELL(PlChar_UpdateRyuAdultRouteMode),
                                                         GUEST_CELL(PlChar_UpdateNinaAdultRouteMode)};
/* D_801D05D0 */
GuestCallback g_PlCharCharacterModeHandlers[3]        = {GUEST_CELL(PlChar_RunPersonalActionMode),
                                                         GUEST_CELL(PlChar_RunWalkInteractMode),
                                                         GUEST_CELL(PlChar_RunSpawnedActorTurnMode)};
