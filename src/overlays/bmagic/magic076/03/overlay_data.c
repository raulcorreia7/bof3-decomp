#include "magic076_03.h"

/* D_801EEC1C */
BMagicDrawRingsStepHandlers BMagic_EffectStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_ReviveSparkLaunch), GUEST_FN(Effect_RingSpreadRise), GUEST_FN(Effect_RingSpreadFade)}
};
