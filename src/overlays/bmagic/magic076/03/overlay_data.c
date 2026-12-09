#include "magic076_03.h"

/* D_801EEC1C */
BMagicDrawRingsStepHandlers BMagic_EffectStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_ReviveSparkLaunch), GUEST_CELL(Effect_RingSpreadRise), GUEST_CELL(Effect_RingSpreadFade)}
};
