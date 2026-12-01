#include "area108_14.h"

Callback g_AreaZombieDragonShardsModeHandlers[3] = {Area_ZombieDragonShardsStart, Area_ZombieDragonShardsBurst, Area_ClearFollowerAndSelf};
Callback D_801F56F4[2]                           = {Area_ZombieDragonShardFly, Area_ZombieDragonShardDrift};
Callback g_AreaZombieDragonDiscModeHandlers[7]   = {
    func_801F36E8, Area_ZombieDragonDiscGrow, Area_ZombieDragonDiscHold, Area_ZombieDragonDiscShrink, Area_ZombieDragonDiscWaitCue, Area_ZombieDragonDiscFade, Area_ZombieDragonDiscEnd};
