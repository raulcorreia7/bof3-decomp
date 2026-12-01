#include "boss008_16.h"

Callback D_800C26A8[2]                    = {func_800C1928, Boss_StepScriptAnimation};
Callback D_800C26B0[4]                    = {func_800C196C, func_800C19C0, func_800C1AB4, func_800C1B48};
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C1CC8, Boss_DoNothing_800C1CD0};
