#include "magic067_03.h"

Callback g_BMagicEffectModeHandlers[4]     = {BMagic_ChillRayRun, BMagic_ChillFlashRun, BMagic_DispatchEffectStepAt12, BMagic_ChillEnemyRun};
Callback g_BMagicChillRayStepHandlers[4]   = {BMagic_ChillRayStart, BMagic_ChillRayGrow, func_801EF4F4, Effect_Drift};
Callback g_BMagicChillFlashStepHandlers[6] = {Effect_ArmCounterNextStep, Effect_CountUpAndStep, Effect_CountDownAndStep, Effect_TickOnTimerZero, Effect_QueueEntry, Effect_TickOnZeroTick};
