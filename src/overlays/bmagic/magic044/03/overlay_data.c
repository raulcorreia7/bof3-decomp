#include "magic044_03.h"

u8            evil_eye_data_3[4] ALIGNED(4)            = {0x02, 0x00, 0x06, 0x00};
/* D_801F0A14 */
GuestCallback g_BMagicEffectModeHandlers[2] ALIGNED(4) = {GUEST_CELL(BMagic_EvilEyeBeamUpdate),
                                                          GUEST_CELL(BMagic_EvilEyeSparkUpdate)};
