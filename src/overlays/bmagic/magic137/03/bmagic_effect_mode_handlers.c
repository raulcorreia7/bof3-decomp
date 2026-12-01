#include "magic137_03.h"

Callback g_BMagicEffectModeHandlers[3] = {func_801EF018, func_801EFC58, Effect_DispatchStep};
Callback D_801F0104[8] = {BMagic_CoronaRayStart, BMagic_ChillRayGrow, func_801EF21C, Effect_Drift, Effect_ArmCounterNextStep, Effect_CountUpAndStep, Effect_CountDownAndStep, Effect_TickOnTimerZero};
