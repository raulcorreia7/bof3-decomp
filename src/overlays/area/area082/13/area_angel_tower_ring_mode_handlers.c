#include "area082_13.h"

Callback g_AreaAngelTowerRingModeHandlers[7] = {Area_AngelTowerRingStart,  Area_AngelTowerRingGrow, Area_AngelTowerRingWait, Area_AngelTowerRingRise,
                                                Area_AngelTowerRingShrink, Area_AngelTowerRingAim,  Area_AngelTowerRingFall};
Callback D_801F5750[5]                       = {Area_AngelTowerSparkStart, Area_AngelTowerSparkRise, Area_AngelTowerSparkEmit, Area_AngelTowerSparkSettle, Area_AngelTowerSparkShrink};
