/* plp457: plchar spawn actor. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF878 */
/* func_801CF8BC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF8BC */

/* D_801CF900 */
Callback g_PlCharReiRouteStepHandlers[6] = {PlChar_StartTurn,     PlChar_RunStepScript,     Actor_EndRoute,
                                            PlChar_StartTurnMomo, PlChar_RunStepScriptMomo, Actor_EndRoute};

/* D_801CF918 */
Callback g_PlCharLinkSlotStepHandlers[3] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};

/* D_801CF924 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartNearestFacingTurn, PlChar_RunStepScriptRyuAdult,
                                                 Actor_EndRoute};

/* D_801CF930 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
/* D_801CF93C */
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateReiRouteMode, PlChar_UpdateMomoRouteMode,
                                                PlChar_UpdateRyuAdultRouteMode};
/* D_801CF948 */
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_ClearFieldMode, PlChar_UpdateLinkSlotMode,
                                                PlChar_RunWalkInteractMode};
