#include "magic129_03.h"

Callback g_BMagicHolocaustBeamStepHandlers[8] = {BMagic_HolocaustBeamAim,  Effect_CountUpTimerByTwoAndStep, BMagic_HolocaustBeamSpawnSparks, BMagic_HolocaustBeamEnd,
                                                 BMagic_HolocaustSparkRun, BMagic_HolocaustSparkPlace,      BMagic_HolocaustSparkRise,       BMagic_HolocaustSparkEnd};
