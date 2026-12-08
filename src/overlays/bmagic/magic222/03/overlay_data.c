#include "magic222_03.h"

/* D_801F0D54 */
Callback g_BMagicEffectModeHandlers[4] ALIGNED(4) = {(Callback)BMagic_CombustionActorUpdate, (Callback)BMagic_CombustionShadowUpdate, (Callback)BMagic_CombustionSparkUpdate,
                                                     (Callback)BMagic_CombustionWaveUpdate};
