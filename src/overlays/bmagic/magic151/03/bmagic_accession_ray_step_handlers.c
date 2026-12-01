#include "magic151_03.h"

Callback g_BMagicAccessionRayStepHandlers[3] = {BMagic_AccessionRayStart, BMagic_AccessionRayGrow, BMagic_AccessionRayFade};

Callback g_BMagicAccessionBandStepHandlers[4] = {BMagic_AccessionBandStart, BMagic_AccessionBandGrow, Effect_Wait, Effect_CountDownByTwoAndEnd};

Callback g_BMagicAccessionGlowStepHandlers[3] = {BMagic_AccessionGlowStart, BMagic_AccessionGlowGrow, Effect_RiseUntilTimerZero};
