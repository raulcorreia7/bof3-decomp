/* plp457: plchar spawn actor. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CF878 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterRouteMode.h"

/* func_801CF8BC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterMode.h"

Callback g_PlCharReiRouteStepHandlers[6] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute, PlChar_StartTurnMomo, PlChar_RunStepScriptMomo, Actor_EndRoute};

Callback g_PlCharLinkSlotStepHandlers[3] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};

Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartNearestFacingTurn, PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateReiRouteMode, PlChar_UpdateMomoRouteMode, PlChar_RunRyuAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_ClearFieldMode, PlChar_UpdateLinkSlotMode, PlChar_RunWalkInteractMode};
