#include "area132_13.h"

Callback g_AreaModeHandlers[3] = {Area_EffectStart, Area_SpawnPeriodicEffect, Area_DoNothing};
Callback D_801F3DE4[2]         = {Area_RunStep, Area_RunStep_801F2F54};
Callback g_AreaStepHandlers[3] = {func_801F2E38, func_801F2E88, func_801F2F20};
Callback D_801F3DF8[2]         = {func_801F2F98, func_801F3048};
