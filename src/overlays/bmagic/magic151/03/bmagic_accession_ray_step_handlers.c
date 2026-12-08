#include "magic151_03.h"

/* D_801F24F0 */
Callback g_BMagicAccessionRayStepHandlers[3] = {BMagic_AccessionRayStart, BMagic_AccessionRayGrow,
                                                BMagic_AccessionRayFade};

/* D_801F24FC */
Callback g_BMagicAccessionBandStepHandlers[4] = {BMagic_AccessionBandStart, BMagic_AccessionBandGrow, Effect_Wait,
                                                 Effect_CountDownByTwoAndEnd};

/* D_801F250C */
Callback g_BMagicAccessionGlowStepHandlers[3] = {BMagic_AccessionGlowStart, BMagic_AccessionGlowGrow,
                                                 Effect_RiseUntilTimerZero};
