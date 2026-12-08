#include "magic120_03.h"

Callback g_BMagicEffectModeHandlers[2] ALIGNED(4) = {(Callback)BMagic_WhelpBreathStreamUpdate, (Callback)BMagic_UpdateStep};
