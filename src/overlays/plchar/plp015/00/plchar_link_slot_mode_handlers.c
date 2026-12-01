#include "plp015_00.h"

Callback g_PlCharLinkSlotModeHandlers[3]  = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunRyuRouteMode, PlChar_RunNinaRouteMode, PlChar_RunMomoRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunWalkProbeMode, PlChar_RunSpawnedActorTurnMode, PlChar_RunLinkSlotMode};
