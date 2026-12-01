#include "magic124_03.h"

StepHandlers4 g_BMagicThundrBreathStepHandlers = {{BMagic_ThundrBreathStart, Effect_RequestTargetOnTimerZero, BMagic_ThundrBreathWaitBolts, Effect_MarkDamagedOnZeroTick}};
