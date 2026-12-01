#include "magic125_03.h"

Callback g_BMagicEffectModeHandlers[5] = {BMagic_DivineBreathBeamRun, BMagic_DivineBreathBeamWallRun, BMagic_DivineBreathBeamPlace, Effect_Rise, Effect_RiseUntilTimerZero};
Callback D_801F05EC[6] = {BMagic_DivineBreathBurstWait, BMagic_DivineBreathBurstShrink, func_801EFAB0, BMagic_DivineBreathMoteRun, BMagic_DivineBreathMoteLaunch, BMagic_DivineBreathMoteOrbit};
