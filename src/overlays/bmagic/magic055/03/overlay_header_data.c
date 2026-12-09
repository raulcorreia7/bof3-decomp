#include "magic055_03.h"

/* D_801EEC04 */
BMagicRingModeHandlers g_BMagicRingModeHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_RingStart), GUEST_FN(BMagic_RingExpand), GUEST_FN(BMagic_RingEnd)}
};
