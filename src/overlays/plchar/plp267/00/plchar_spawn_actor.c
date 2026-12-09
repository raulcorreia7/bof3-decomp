/* plp267: plchar spawn actor. */
#include "plp267_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0900 */
/* func_801D0944 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0944 */

/* D_801D0988 */
GuestCallback g_PlCharGarrRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnGarr),
                                                  GUEST_CELL(PlChar_RunStepScriptGarr), GUEST_CELL(Actor_EndRoute)};

/* D_801D0994 */
GuestCallback g_PlCharGarrFieldTaskStepHandlers[2]  = {GUEST_CELL(PlChar_RunGarrFieldTask),
                                                       GUEST_CELL(PlChar_TickPauseTimer)};
/* D_801D099C */
GuestCallback g_PlCharPecoRouteStepHandlers[3]      = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                       GUEST_CELL(PlChar_RunAnimation)};
/* D_801D09A8 */
GuestCallback g_PlCharPersonalActionStepHandlers[2] = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                       GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801D09B0 */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(PlChar_FaceFreeDirection), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801D09C4 */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_ReleaseSpawnedActor), GUEST_CELL(PlChar_ClearModeIfUnused)};

/* D_801D09D0 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartNearestFacingTurn), GUEST_CELL(PlChar_RunStepScriptRyuAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801D09DC */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};
/* D_801D09E8 */
GuestCallback g_PlCharRouteModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateGarrRouteMode),
                                                     GUEST_CELL(PlChar_UpdatePecoRouteMode),
                                                     GUEST_CELL(PlChar_UpdateRyuAdultRouteMode)};
/* D_801D09F4 */
GuestCallback g_PlCharCharacterModeHandlers[3]    = {GUEST_CELL(PlChar_UpdateGarrFieldTaskMode),
                                                     GUEST_CELL(PlChar_RunPersonalActionMode),
                                                     GUEST_CELL(PlChar_RunWalkInteractMode)};
