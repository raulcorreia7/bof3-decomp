#include "magic044_03.h"

u8       evil_eye_data_3[4] ALIGNED(4)            = {0x02, 0x00, 0x06, 0x00};
Callback g_BMagicEffectModeHandlers[2] ALIGNED(4) = {(Callback)BMagic_EvilEyeBeamUpdate, (Callback)BMagic_EvilEyeSparkUpdate};
