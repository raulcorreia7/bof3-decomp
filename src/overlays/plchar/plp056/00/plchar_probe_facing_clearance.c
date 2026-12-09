/* plp056: probe facing clearance. */
#include "plp056_00.h"

/* func_801D066C */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801D07D0 */
/* func_801D0814 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0814 */

/* D_801D0858 */
GuestCallback g_PlCharRyuRouteModeStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnRyu),
                                                     GUEST_CELL(PlChar_RunStepScriptRyu), GUEST_CELL(Actor_EndRoute)};

/* D_801D0864 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingInteract), GUEST_CELL(PlChar_RunFacingInteract), GUEST_CELL(PlChar_AdvanceScript)};

/* D_801D0870 */
GuestCallback g_PlCharMomoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_AdvanceFacingTurn),
                                                  GUEST_CELL(Actor_EndRoute)};

/* D_801D087C */
GuestCallback g_PlCharLinkSlotStepHandlers[3]  = {GUEST_CELL(PlChar_StartFreeFacing), GUEST_CELL(PlChar_ClaimLinkSlot),
                                                  GUEST_CELL(PlChar_PollScriptRequest)};
/* D_801D0888 */
GuestCallback g_PlCharPecoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnPeco), GUEST_CELL(PlChar_RunStepScript),
                                                  GUEST_CELL(PlChar_RunAnimation)};
/* D_801D0894 */
GuestCallback g_PlCharPersonalActionStepHandlers[2]    = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                          GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801D089C */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(PlChar_FaceFreeDirection), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801D08B0 */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_ReleaseSpawnedActor), GUEST_CELL(PlChar_ClearModeIfUnused)};
/* D_801D08BC */
GuestCallback g_PlCharRouteModeHandlers[3]     = {GUEST_CELL(PlChar_UpdateRyuRouteMode),
                                                  GUEST_CELL(PlChar_UpdateMomoRouteMode),
                                                  GUEST_CELL(PlChar_UpdatePecoRouteMode)};
/* D_801D08C8 */
GuestCallback g_PlCharCharacterModeHandlers[3] = {GUEST_CELL(PlChar_RunWalkInteractMode),
                                                  GUEST_CELL(PlChar_UpdateLinkSlotMode),
                                                  GUEST_CELL(PlChar_RunPersonalActionMode)};
