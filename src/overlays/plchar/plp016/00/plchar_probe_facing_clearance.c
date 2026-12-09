/* plp016: probe facing clearance. */
#include "plp016_00.h"

/* func_801D0444 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801D05A8 */
/* func_801D05EC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D05EC */

/* D_801D0630 */
GuestCallback g_PlCharRyuRouteModeStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnRyu),
                                                     GUEST_CELL(PlChar_RunStepScriptRyu), GUEST_CELL(Actor_EndRoute)};

/* D_801D063C */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingInteract), GUEST_CELL(PlChar_RunFacingInteract), GUEST_CELL(PlChar_AdvanceScript)};

/* D_801D0648 */
GuestCallback g_PlCharNinaRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                  GUEST_CELL(Actor_EndRoute)};

/* D_801D0654 */
GuestCallback g_PlCharSpawnedActorTurnStepHandlers[2] = {GUEST_CELL(PlChar_StartSpawnedActorTurn),
                                                         GUEST_CELL(PlChar_ClearModeIfSlotFree)};
/* D_801D065C */
GuestCallback g_PlCharPecoRouteStepHandlers[3]        = {
    GUEST_CELL(PlChar_StartTurnPeco), GUEST_CELL(PlChar_RunStepScriptPeco), GUEST_CELL(PlChar_RunAnimation)};
/* D_801D0668 */
GuestCallback g_PlCharPersonalActionStepHandlers[2]    = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                          GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801D0670 */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(PlChar_FaceFreeDirection), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801D0684 */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_ReleaseSpawnedActor), GUEST_CELL(PlChar_ClearModeIfUnused)};
/* D_801D0690 */
GuestCallback g_PlCharRouteModeHandlers[3]     = {GUEST_CELL(PlChar_UpdateRyuRouteMode),
                                                  GUEST_CELL(PlChar_UpdateNinaRouteMode),
                                                  GUEST_CELL(PlChar_UpdatePecoRouteMode)};
/* D_801D069C */
GuestCallback g_PlCharCharacterModeHandlers[3] = {GUEST_CELL(PlChar_RunWalkInteractMode),
                                                  GUEST_CELL(PlChar_RunSpawnedActorTurnMode),
                                                  GUEST_CELL(PlChar_RunPersonalActionMode)};
