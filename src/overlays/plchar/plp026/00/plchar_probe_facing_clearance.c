/* plp026: probe facing clearance. */
#include "plp026_00.h"
#include "engine/game/00/game_00.h"

/* func_801D0868 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.h"

/* func_801D09CC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterRouteMode.h"

/* func_801D0A10 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterMode.h"

Callback g_PlCharRyuRouteModeStepHandlers[3] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_StartFacingInteract, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptGarr, Actor_EndRoute};

Callback g_PlCharGarrFieldTaskStepHandlers[2]     = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};
Callback g_PlCharPecoRouteStepHandlers[3]         = {PlChar_StartTurnPeco, PlChar_RunStepScript, PlChar_RunAnimation};
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};
Callback g_PlCharRouteModeHandlers[3]             = {PlChar_UpdateRyuRouteMode, PlChar_UpdateGarrRouteMode, PlChar_RunPecoRouteMode};
Callback g_PlCharCharacterModeHandlers[3]         = {PlChar_RunWalkInteractMode, PlChar_UpdateGarrFieldTaskMode, PlChar_RunPersonalActionMode};
