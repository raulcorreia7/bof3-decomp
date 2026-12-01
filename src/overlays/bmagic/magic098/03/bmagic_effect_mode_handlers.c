#include "magic098_03.h"

Callback g_BMagicEffectModeHandlers[5] = {BMagic_LightningBoltRun, Effect_CountDownAndPickRandom, BMagic_LightningBoltRise, Effect_ReleaseTarget, Effect_CountDownByTwoAndEnd};
