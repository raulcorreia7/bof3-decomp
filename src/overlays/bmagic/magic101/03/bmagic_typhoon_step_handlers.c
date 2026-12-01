#include "magic101_03.h"

StepHandlers5 g_BMagicTyphoonStepHandlers = {{BMagic_TyphoonStart, BMagic_TyphoonHit, Effect_CountDownTimerNextStep, BMagic_TyphoonWait, Effect_MarkDamagedOnZeroTick}};
