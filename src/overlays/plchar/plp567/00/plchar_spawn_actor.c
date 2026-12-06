/* plp567: plchar spawn actor. */
#include "plp567_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801D0704 */
#include "overlays/plchar/shared/PlChar_RunCharacterRouteMode.h"

/* func_801D0748 */
#include "overlays/plchar/shared/PlChar_RunCharacterMode.h"

Callback g_PlCharMomoRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptMomo, Actor_EndRoute};

Callback g_PlCharLinkSlotStepHandlers[3]          = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
Callback g_PlCharPecoRouteStepHandlers[3]         = {PlChar_StartTurnPeco, PlChar_RunStepScript, PlChar_RunAnimation};
Callback g_PlCharPersonalActionModeHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubModeHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

Callback g_PlCharRyuAdultRouteModeHandlers[3] = {PlChar_StartNearestFacingTurn, PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

Callback g_PlCharWalkInteractModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_RunMomoRouteMode, PlChar_RunPecoRouteMode, PlChar_RunRyuAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_RunLinkSlotMode, PlChar_RunPersonalActionMode, PlChar_RunWalkInteractMode};
