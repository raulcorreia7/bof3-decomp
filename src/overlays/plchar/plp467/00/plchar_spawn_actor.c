/* plp467: plchar spawn actor. */
#include "plp467_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0324 */
/* func_801D0368 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0368 */

/* D_801D03AC */
GuestCallback g_PlCharReiRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                 GUEST_CELL(Actor_EndRoute)};

/* D_801D03B8 */
GuestCallback g_PlCharPecoRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartTurnPeco), GUEST_CELL(PlChar_RunStepScriptPeco), GUEST_CELL(PlChar_RunAnimation)};
/* D_801D03C4 */
GuestCallback g_PlCharPersonalActionStepHandlers[2]    = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                          GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801D03CC */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(PlChar_FaceFreeDirection), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801D03E0 */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {GUEST_CELL(func_801CF180), GUEST_CELL(PlChar_ReleaseSpawnedActor),
                                                      GUEST_CELL(PlChar_ClearModeIfUnused)};

/* D_801D03EC */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_RunStepScriptRyuAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801D03F8 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};
/* D_801D0404 */
GuestCallback g_PlCharRouteModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateReiRouteMode),
                                                     GUEST_CELL(PlChar_UpdatePecoRouteMode),
                                                     GUEST_CELL(PlChar_UpdateRyuAdultRouteMode)};
/* D_801D0410 */
GuestCallback g_PlCharCharacterModeHandlers[3]    = {GUEST_CELL(PlChar_ClearFieldMode),
                                                     GUEST_CELL(PlChar_RunPersonalActionMode),
                                                     GUEST_CELL(PlChar_RunWalkInteractMode)};
