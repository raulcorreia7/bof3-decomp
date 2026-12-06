/* plp257: plchar spawn actor. */
#include "plp257_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CFE54 */
#include "overlays/plchar/shared/PlChar_RunCharacterRouteMode.h"

/* func_801CFE98 */
#include "overlays/plchar/shared/PlChar_RunCharacterMode.h"

Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr, Actor_EndRoute};

Callback g_PlCharGarrFieldTaskStepHandlers[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

Callback g_PlCharMomoRouteModeHandlers[3] = {PlChar_StartTurn, PlChar_AdvanceFacingTurn, Actor_EndRoute};

Callback g_PlCharLinkSlotModeHandlers[3] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};

Callback g_PlCharRyuAdultRouteModeHandlers[3] = {PlChar_StartNearestFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharWalkInteractModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_RunGarrRouteMode, PlChar_RunMomoRouteMode, PlChar_RunRyuAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_RunGarrFieldTaskMode, PlChar_RunLinkSlotMode, PlChar_RunWalkInteractMode};
