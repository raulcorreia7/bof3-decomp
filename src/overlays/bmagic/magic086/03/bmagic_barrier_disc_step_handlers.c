#include "magic086_03.h"

Callback g_BMagicBarrierDiscStepHandlers[3] = {BMagic_BarrierDiscGrow, BMagic_BarrierDiscWait, BMagic_BarrierDiscEnd};
Callback g_BMagicBarrierRingStepHandlers[6] = {Effect_CountUpAndStep, BMagic_BarrierRingGrow, BMagic_BarrierRingHold, Effect_CountDownTickerAndStep, BMagic_BarrierRingShrink, BMagic_BarrierRingEnd};
Callback D_801F0384[3]                      = {Effect_NextStepOnLastTick, BMagic_BarrierSparkWait, BMagic_BarrierSparkFall};
