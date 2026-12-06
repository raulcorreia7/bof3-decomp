/* plp267: plchar spawn actor. */
#include "plp267_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801D0900 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterRouteMode.h"

/* func_801D0944 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterMode.h"

Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr, Actor_EndRoute};

Callback g_PlCharGarrFieldTaskStepHandlers[2]     = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};
Callback g_PlCharPecoRouteStepHandlers[3]         = {PlChar_StartTurn, PlChar_RunStepScript, PlChar_RunAnimation};
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartNearestFacingTurn, PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateGarrRouteMode, PlChar_RunPecoRouteMode, PlChar_RunRyuAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_UpdateGarrFieldTaskMode, PlChar_RunPersonalActionMode, PlChar_RunWalkInteractMode};
