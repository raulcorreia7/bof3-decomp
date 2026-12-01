#include "boss036_16.h"

Callback g_BossStepHandlers[2]            = {func_800C18FC, func_800C1980};
Callback g_BossStep2Handlers[2]           = {func_800C1A98, func_800C1AE8};
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C1B64, func_800C1B6C};
