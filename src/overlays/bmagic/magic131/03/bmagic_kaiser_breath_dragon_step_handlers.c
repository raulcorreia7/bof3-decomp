#include "magic131_03.h"

Callback g_BMagicEffectModeHandlers[4] = {BMagic_KaiserBreathUpdateDragon, BMagic_KaiserBreathUpdateFlash, BMagic_KaiserBreathRunRings, BMagic_KaiserBreathRunBeam};

Callback g_BMagicKaiserBreathDragonStepHandlers[8] = {BMagic_KaiserBreathDragonStart,   BMagic_KaiserBreathDragonFlyIn,      BMagic_KaiserBreathDragonSettle, BMagic_KaiserBreathDragonHover,
                                                      BMagic_KaiserBreathDragonBreathe, BMagic_KaiserBreathDragonBreatheEnd, BMagic_KaiserBreathDragonLeave,  BMagic_KaiserBreathDragonEnd};

Callback g_BMagicKaiserBreathFlashStepHandlers[5] = {Effect_ClearTimerNextStep, Effect_CountUpByTwoAndStep, BMagic_KaiserBreathFlashHold, Effect_CountDownAndStep, Effect_TickOnTimerZero};

Callback g_BMagicKaiserBreathRingsStepHandlers[2] = {BMagic_KaiserBreathRingsStart, BMagic_KaiserBreathRingsGrow};
