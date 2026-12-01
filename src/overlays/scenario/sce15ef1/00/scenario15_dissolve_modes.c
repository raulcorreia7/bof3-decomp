#include "sce15ef1_00.h"

Callback g_Scenario15DissolveModes[6] = {Scene_Scenario15DissolveSpawnCopy,   Scene_Scenario15DissolveCapture,  Scene_Scenario15DissolveSampleDots,
                                         Scene_Scenario15DissolveScatterDots, Scene_Scenario15DissolveStepDots, Scene_ClearActor};
Callback g_Scenario15RingModes[4]     = {Scene_Scenario15RingStart, Scene_Scenario15RingGrow, Scene_Scenario15RingRewind, Scene_Scenario15RingShrink};
