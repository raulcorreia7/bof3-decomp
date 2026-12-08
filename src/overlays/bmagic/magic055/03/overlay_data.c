#include "magic055_03.h"

Callback g_BMagicRingBandModeHandlers[4] ALIGNED(4) = {(Callback)BMagic_RingBandWait, (Callback)BMagic_RingBandShrink, (Callback)BMagic_RingBandEnd, (Callback)BMagic_RingBandFade};
