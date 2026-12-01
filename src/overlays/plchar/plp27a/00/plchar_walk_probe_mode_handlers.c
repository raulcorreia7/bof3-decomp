#include "plp27a_00.h"

Callback g_PlCharWalkProbeModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingProbe, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunGarrRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_ClearFieldMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunGarrFieldTaskMode, PlChar_RunWalkProbeMode, func_801CF868};
