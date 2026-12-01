#include "plp056_00.h"

Callback g_PlCharLinkSlotModeHandlers[3]          = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
Callback g_PlCharPecoRouteModeHandlers[3]         = {PlChar_StartTurnPeco, PlChar_RunStepScript, PlChar_RunAnimation};
Callback g_PlCharPersonalActionModeHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubModeHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubModeHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};
Callback g_PlCharRouteModeHandlers[3]             = {PlChar_RunRyuRouteMode, PlChar_RunMomoRouteMode, PlChar_RunPecoRouteMode};
Callback g_PlCharCharacterModeHandlers[3]         = {PlChar_RunWalkProbeMode, PlChar_RunLinkSlotMode, PlChar_RunPersonalActionMode};
