/* plp457: plchar spawn actor. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF878 */
/* func_801CF8BC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF8BC */

/* D_801CF900 */
GuestCallback g_PlCharReiRouteStepHandlers[6] = {GUEST_CELL(PlChar_StartTurn),         GUEST_CELL(PlChar_RunStepScript),
                                                 GUEST_CELL(Actor_EndRoute),           GUEST_CELL(PlChar_StartTurnMomo),
                                                 GUEST_CELL(PlChar_RunStepScriptMomo), GUEST_CELL(Actor_EndRoute)};

/* D_801CF918 */
GuestCallback g_PlCharLinkSlotStepHandlers[3] = {GUEST_CELL(PlChar_StartFreeFacing), GUEST_CELL(PlChar_ClaimLinkSlot),
                                                 GUEST_CELL(PlChar_PollScriptRequest)};

/* D_801CF924 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartNearestFacingTurn), GUEST_CELL(PlChar_RunStepScriptRyuAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801CF930 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};
/* D_801CF93C */
GuestCallback g_PlCharRouteModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateReiRouteMode),
                                                     GUEST_CELL(PlChar_UpdateMomoRouteMode),
                                                     GUEST_CELL(PlChar_UpdateRyuAdultRouteMode)};
/* D_801CF948 */
GuestCallback g_PlCharCharacterModeHandlers[3]    = {
    GUEST_CELL(PlChar_ClearFieldMode), GUEST_CELL(PlChar_UpdateLinkSlotMode), GUEST_CELL(PlChar_RunWalkInteractMode)};
