#include "magic222_03.h"

Callback g_BMagicCombustionWaveStepHandlers[5] = {BMagic_CombustionWavePlace, Effect_CountUpByTwoAndStep, BMagic_CombustionWaveWait, BMagic_CombustionWaveRise, BMagic_CombustionWaveEnd};
