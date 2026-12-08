#include "magic015_00.h"

/* D_801F1630 */
Callback g_BMagicEffectModeHandlers[4] ALIGNED(4) = {(Callback)BMagic_ChargeLeadUpdate, (Callback)BMagic_ChargeTrailUpdate, (Callback)BMagic_ChargeImageUpdate, (Callback)BMagic_FlyingKickImageUpdate};
u8       D_801F1640[2][2] ALIGNED(4)              = {{0x04, 0x03}, {0x03, 0x02}};
