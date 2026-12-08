/* plp257: plchar spawn actor. */
#include "plp257_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CFE54 */
/* func_801CFE98 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFE98 */

/* D_801CFEDC */
Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr, Actor_EndRoute};

/* D_801CFEE8 */
Callback g_PlCharGarrFieldTaskStepHandlers[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

/* D_801CFEF0 */
Callback g_PlCharMomoRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_AdvanceFacingTurn, Actor_EndRoute};

/* D_801CFEFC */
Callback g_PlCharLinkSlotStepHandlers[3] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};

/* D_801CFF08 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartNearestFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CFF14 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
/* D_801CFF20 */
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateGarrRouteMode, PlChar_UpdateMomoRouteMode,
                                                PlChar_UpdateRyuAdultRouteMode};
/* D_801CFF2C */
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_UpdateGarrFieldTaskMode, PlChar_UpdateLinkSlotMode,
                                                PlChar_RunWalkInteractMode};
