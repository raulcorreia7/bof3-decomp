/* plp257: plchar spawn actor. */
#include "plp257_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CFE54 */
/* func_801CFE98 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFE98 */

/* D_801CFEDC */
GuestCallback g_PlCharGarrRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnGarr),
                                                  GUEST_CELL(PlChar_RunStepScriptGarr), GUEST_CELL(Actor_EndRoute)};

/* D_801CFEE8 */
GuestCallback g_PlCharGarrFieldTaskStepHandlers[2] = {GUEST_CELL(PlChar_RunGarrFieldTask),
                                                      GUEST_CELL(PlChar_TickPauseTimer)};

/* D_801CFEF0 */
GuestCallback g_PlCharMomoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_AdvanceFacingTurn),
                                                  GUEST_CELL(Actor_EndRoute)};

/* D_801CFEFC */
GuestCallback g_PlCharLinkSlotStepHandlers[3] = {GUEST_CELL(PlChar_StartFreeFacing), GUEST_CELL(PlChar_ClaimLinkSlot),
                                                 GUEST_CELL(PlChar_PollScriptRequest)};

/* D_801CFF08 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartNearestFacingTurn),
                                                      GUEST_CELL(PlChar_RunStepScript), GUEST_CELL(Actor_EndRoute)};

/* D_801CFF14 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};
/* D_801CFF20 */
GuestCallback g_PlCharRouteModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateGarrRouteMode),
                                                     GUEST_CELL(PlChar_UpdateMomoRouteMode),
                                                     GUEST_CELL(PlChar_UpdateRyuAdultRouteMode)};
/* D_801CFF2C */
GuestCallback g_PlCharCharacterModeHandlers[3]    = {GUEST_CELL(PlChar_UpdateGarrFieldTaskMode),
                                                     GUEST_CELL(PlChar_UpdateLinkSlotMode),
                                                     GUEST_CELL(PlChar_RunWalkInteractMode)};
