#include "magic131_03.h"

Callback g_BMagicKaiserBreathFlashStepHandlers[5] = {Effect_ClearTimerNextStep, Effect_CountUpByTwoAndStep, BMagic_KaiserBreathFlashHold, Effect_CountDownAndStep, Effect_TickOnTimerZero};
