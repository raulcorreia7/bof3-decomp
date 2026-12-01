#include "magic103_03.h"

Callback g_BMagicSimoonGlowStepHandlers[4] = {BMagic_SimoonGlowPlace, BMagic_SimoonGlowGrow, BMagic_SimoonGlowRise, BMagic_SimoonGlowEnd};

Callback g_BMagicSimoonShadowStepHandlers[4] = {BMagic_SimoonShadowPlace, BMagic_SimoonShadowGrow, Effect_CountUpAndStepAt30, Effect_CountDownTimerCapped};
