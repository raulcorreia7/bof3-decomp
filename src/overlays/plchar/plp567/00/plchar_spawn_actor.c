/* plp567: plchar spawn actor. */
#include "plp567_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0704 */
/* func_801D0748 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0748 */

/* D_801D078C */
GuestCallback g_PlCharMomoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScriptMomo),
                                                  GUEST_CELL(Actor_EndRoute)};

/* D_801D0798 */
GuestCallback g_PlCharLinkSlotStepHandlers[3]  = {GUEST_CELL(PlChar_StartFreeFacing), GUEST_CELL(PlChar_ClaimLinkSlot),
                                                  GUEST_CELL(PlChar_PollScriptRequest)};
/* D_801D07A4 */
GuestCallback g_PlCharPecoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnPeco), GUEST_CELL(PlChar_RunStepScript),
                                                  GUEST_CELL(PlChar_RunAnimation)};
/* D_801D07B0 */
GuestCallback g_PlCharPersonalActionStepHandlers[2]    = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                          GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801D07B8 */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(PlChar_FaceFreeDirection), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801D07CC */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_ReleaseSpawnedActor), GUEST_CELL(PlChar_ClearModeIfUnused)};

/* D_801D07D8 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartNearestFacingTurn), GUEST_CELL(PlChar_RunStepScriptRyuAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801D07E4 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};
/* D_801D07F0 */
GuestCallback g_PlCharRouteModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateMomoRouteMode),
                                                     GUEST_CELL(PlChar_UpdatePecoRouteMode),
                                                     GUEST_CELL(PlChar_UpdateRyuAdultRouteMode)};
/* D_801D07FC */
GuestCallback g_PlCharCharacterModeHandlers[3]    = {GUEST_CELL(PlChar_UpdateLinkSlotMode),
                                                     GUEST_CELL(PlChar_RunPersonalActionMode),
                                                     GUEST_CELL(PlChar_RunWalkInteractMode)};
