#include "boss018_16.h"

Callback g_BossStepHandlers[3] = {func_800C203C, Boss_DoNothing_800C2064, Boss_DoNothing_800C206C};
Callback D_800C2DB8[3]         = {Boss_ClearAction, func_800C20BC, Boss_DoNothing_800C210C};
