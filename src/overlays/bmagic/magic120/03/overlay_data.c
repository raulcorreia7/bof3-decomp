#include "magic120_03.h"

/* D_801F0CA8 */
GuestCallback g_BMagicEffectModeHandlers[2] ALIGNED(4) = {GUEST_CELL(BMagic_WhelpBreathStreamUpdate),
                                                          GUEST_CELL(BMagic_UpdateStep)};
