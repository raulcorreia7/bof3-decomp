#include "magic062_03.h"

Callback g_BMagicEffectModeHandlers[2]       = {BMagic_CelerityAuraRun, BMagic_DispatchEffectStepAt5};
Callback g_BMagicCelerityAuraStepHandlers[9] = {Effect_CountUpAndStep, Effect_StepWhileTickUnderThree, Effect_TickOnTimerZero,   Effect_CountDownAndStep, Effect_LaunchFromRing, func_801EFD80,
                                                func_801EFE74,         BMagic_SteroidsSpikeSpin,       BMagic_SteroidsSpikeOrbit};
