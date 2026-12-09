/* plp026: probe facing clearance. */
#include "plp026_00.h"

/* func_801D0868 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801D09CC */
/* func_801D0A10 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0A10 */

/* D_801D0A54 */
GuestCallback g_PlCharRyuRouteModeStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnRyu),
                                                     GUEST_CELL(PlChar_RunStepScriptRyu), GUEST_CELL(Actor_EndRoute)};

/* D_801D0A60 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingInteract), GUEST_CELL(PlChar_RunFacingInteract), GUEST_CELL(PlChar_AdvanceScript)};

/* D_801D0A6C */
GuestCallback g_PlCharGarrRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScriptGarr),
                                                  GUEST_CELL(Actor_EndRoute)};

/* D_801D0A78 */
GuestCallback g_PlCharGarrFieldTaskStepHandlers[2] = {GUEST_CELL(PlChar_RunGarrFieldTask),
                                                      GUEST_CELL(PlChar_TickPauseTimer)};
/* D_801D0A80 */
GuestCallback g_PlCharPecoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnPeco), GUEST_CELL(PlChar_RunStepScript),
                                                  GUEST_CELL(PlChar_RunAnimation)};
/* D_801D0A8C */
GuestCallback g_PlCharPersonalActionStepHandlers[2]    = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                          GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801D0A94 */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(PlChar_FaceFreeDirection), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801D0AA8 */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_ReleaseSpawnedActor), GUEST_CELL(PlChar_ClearModeIfUnused)};
/* D_801D0AB4 */
GuestCallback g_PlCharRouteModeHandlers[3]     = {GUEST_CELL(PlChar_UpdateRyuRouteMode),
                                                  GUEST_CELL(PlChar_UpdateGarrRouteMode),
                                                  GUEST_CELL(PlChar_UpdatePecoRouteMode)};
/* D_801D0AC0 */
GuestCallback g_PlCharCharacterModeHandlers[3] = {GUEST_CELL(PlChar_RunWalkInteractMode),
                                                  GUEST_CELL(PlChar_UpdateGarrFieldTaskMode),
                                                  GUEST_CELL(PlChar_RunPersonalActionMode)};
