#include "plp025_00.h"

Callback g_PlCharLinkSlotModeHandlers[3]  = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunRyuRouteMode, PlChar_RunGarrRouteMode, PlChar_RunMomoRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunWalkProbeMode, PlChar_RunGarrFieldTaskMode, PlChar_RunLinkSlotMode};
