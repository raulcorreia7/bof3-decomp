#include "magic129_03.h"

Callback g_BMagicEffectModeHandlers[1] = {BMagic_HolocaustBeamUpdate};

Callback g_BMagicHolocaustBeamStepHandlers[8] = {BMagic_HolocaustBeamAim,     Effect_CountUpTimerByTwoAndStep, BMagic_HolocaustBeamSpawnSparks, BMagic_HolocaustBeamEnd,
                                                 BMagic_HolocaustSparkUpdate, BMagic_HolocaustSparkPlace,      BMagic_HolocaustSparkRise,       BMagic_HolocaustSparkEnd};
