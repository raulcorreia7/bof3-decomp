/* plp467: plchar spawn actor. */
#include "plp467_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801D0324 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterRouteMode.h"

/* func_801D0368 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterMode.h"

Callback g_PlCharReiRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharPecoRouteStepHandlers[3]         = {PlChar_StartTurnPeco, PlChar_RunStepScriptPeco, PlChar_RunAnimation};
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {func_801CF180, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateReiRouteMode, PlChar_RunPecoRouteMode, PlChar_RunRyuAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_ClearFieldMode, PlChar_RunPersonalActionMode, PlChar_RunWalkInteractMode};
