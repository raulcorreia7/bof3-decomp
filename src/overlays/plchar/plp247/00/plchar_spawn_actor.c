/* plp247: plchar spawn actor. */
#include "plp247_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CFA74 */
/* func_801CFAB8 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFAB8 */

/* D_801CFAFC */
GuestCallback g_PlCharGarrRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnGarr),
                                                  GUEST_CELL(PlChar_RunStepScriptGarr), GUEST_CELL(Actor_EndRoute)};

/* D_801CFB08 */
GuestCallback g_PlCharGarrFieldTaskStepHandlers[2] = {GUEST_CELL(PlChar_RunGarrFieldTask),
                                                      GUEST_CELL(PlChar_TickPauseTimer)};

/* D_801CFB10 */
GuestCallback g_PlCharReiRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                 GUEST_CELL(Actor_EndRoute)};

/* D_801CFB1C */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_RunStepScriptRyuAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801CFB28 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};
/* D_801CFB34 */
GuestCallback g_PlCharRouteModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateGarrRouteMode),
                                                     GUEST_CELL(PlChar_UpdateReiRouteMode),
                                                     GUEST_CELL(PlChar_UpdateRyuAdultRouteMode)};
/* D_801CFB40 */
GuestCallback g_PlCharCharacterModeHandlers[3]    = {GUEST_CELL(PlChar_UpdateGarrFieldTaskMode),
                                                     GUEST_CELL(PlChar_ClearFieldMode),
                                                     GUEST_CELL(PlChar_RunWalkInteractMode)};
