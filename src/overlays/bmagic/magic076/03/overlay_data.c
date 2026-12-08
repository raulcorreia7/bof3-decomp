#include "magic076_03.h"

/* D_801EEC1C */
BMagicDrawRingsStepHandlers BMagic_EffectStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_ReviveSparkLaunch, (Callback)Effect_RingSpreadRise, (Callback)Effect_RingSpreadFade}
};
