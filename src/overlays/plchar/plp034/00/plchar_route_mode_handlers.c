#include "plp034_00.h"

Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunRyuRouteMode, PlChar_RunTeepoRouteMode, PlChar_RunReiRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunWalkProbeMode, PlChar_RunPersonalActionMode, PlChar_ClearFieldMode};
