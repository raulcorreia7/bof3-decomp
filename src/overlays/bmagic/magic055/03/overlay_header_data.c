#include "magic055_03.h"

/* D_801EEC04 */
BMagicRingModeHandlers g_BMagicRingModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_RingStart), GUEST_CELL(BMagic_RingExpand), GUEST_CELL(BMagic_RingEnd)}
};
