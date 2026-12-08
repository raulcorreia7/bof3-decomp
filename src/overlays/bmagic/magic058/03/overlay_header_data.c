#include "magic058_03.h"

BMagicSanctuaryStepHandlers g_BMagicSanctuaryStepHandlers       ALIGNED(4) = {{(Callback)BMagic_SanctuaryStart, (Callback)BMagic_SanctuaryMessage, (Callback)BMagic_SanctuaryEnd}};
BMagicSanctuaryStepHandlers g_BMagicSanctuaryWaveStepHandlers   ALIGNED(4) = {{(Callback)BMagic_SanctuaryRingStart, (Callback)BMagic_SanctuaryWaveExpand, (Callback)Effect_TickDownAndClear}};
BMagicSanctuaryStepHandlers g_BMagicSanctuaryRippleStepHandlers ALIGNED(4) = {{(Callback)BMagic_SanctuaryMoteWait, (Callback)BMagic_SanctuaryMoteSlow, (Callback)BMagic_SanctuaryRippleFade}};
