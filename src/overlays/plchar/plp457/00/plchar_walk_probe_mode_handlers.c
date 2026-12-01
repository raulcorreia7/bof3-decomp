#include "plp457_00.h"

Callback g_PlCharWalkProbeModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingProbe, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunReiRouteMode, PlChar_RunMomoRouteMode, PlChar_RunRyuAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_ClearFieldMode, PlChar_RunLinkSlotMode, PlChar_RunWalkProbeMode};
