#include "magic103_03.h"

/* D_801F07C4 */
Callback g_BMagicSimoonGlowStepHandlers[4] = {BMagic_SimoonGlowPlace, BMagic_SimoonGlowGrow, BMagic_SimoonGlowRise,
                                              BMagic_SimoonGlowEnd};

/* D_801F07D4 */
Callback g_BMagicSimoonShadowStepHandlers[4] = {BMagic_SimoonShadowPlace, BMagic_SimoonShadowGrow,
                                                Effect_HoldShadowStep, Effect_CountDownTimerCapped};
