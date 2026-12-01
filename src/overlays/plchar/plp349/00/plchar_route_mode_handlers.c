#include "plp349_00.h"

Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunTeepoRouteMode, PlChar_RunReiRouteMode, func_801CF544};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunPersonalActionMode, PlChar_ClearFieldMode, func_801CF554};
