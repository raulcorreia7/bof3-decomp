#include "magic055_03.h"

/* D_801EFC64 */
GuestCallback g_BMagicRingBandModeHandlers[4] ALIGNED(4) = {
    GUEST_CELL(BMagic_RingBandWait), GUEST_CELL(BMagic_RingBandShrink), GUEST_CELL(BMagic_RingBandEnd),
    GUEST_CELL(BMagic_RingBandFade)};
