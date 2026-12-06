/* plp016: probe facing clearance. */
#include "plp016_00.h"
#include "engine/game/00/game_00.h"

/* func_801D0444 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.h"

/* func_801D05A8 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterRouteMode.h"

/* func_801D05EC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterMode.h"

Callback g_PlCharRyuRouteModeStepHandlers[3] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_StartFacingInteract, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharNinaRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharSpawnedActorTurnStepHandlers[2]  = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
Callback g_PlCharPecoRouteStepHandlers[3]         = {PlChar_StartTurnPeco, PlChar_RunStepScriptPeco, PlChar_RunAnimation};
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};
Callback g_PlCharRouteModeHandlers[3]             = {PlChar_UpdateRyuRouteMode, PlChar_UpdateNinaRouteMode, PlChar_RunPecoRouteMode};
Callback g_PlCharCharacterModeHandlers[3]         = {PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode, PlChar_RunPersonalActionMode};
