#include "plp467_00.h"

Callback g_PlCharWalkProbeModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingProbe, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunReiRouteMode, PlChar_RunPecoRouteMode, PlChar_RunRyuAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_ClearFieldMode, PlChar_RunPersonalActionMode, PlChar_RunWalkProbeMode};
