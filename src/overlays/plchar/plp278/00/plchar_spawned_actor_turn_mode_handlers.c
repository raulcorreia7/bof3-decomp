#include "plp278_00.h"

Callback g_PlCharSpawnedActorTurnModeHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_RunGarrRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_RunNinaAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_RunGarrFieldTaskMode, PlChar_RunWalkProbeMode, PlChar_RunSpawnedActorTurnMode};
