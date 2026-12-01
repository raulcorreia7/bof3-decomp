#include "plp012_00.h"

Callback g_PlCharGarrFieldTaskModeHandlers[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};
Callback g_PlCharRouteModeHandlers[3]         = {PlChar_RunRyuRouteMode, PlChar_RunNinaRouteMode, PlChar_RunGarrRouteMode};
Callback g_PlCharCharacterModeHandlers[3]     = {PlChar_RunWalkProbeMode, PlChar_RunSpawnedActorTurnMode, PlChar_RunGarrFieldTaskMode};
