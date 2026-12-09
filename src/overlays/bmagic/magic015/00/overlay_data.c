#include "magic015_00.h"

/* D_801F1630 */
GuestCallback g_BMagicEffectModeHandlers[4] ALIGNED(4) = {
    GUEST_CELL(BMagic_ChargeLeadUpdate), GUEST_CELL(BMagic_ChargeTrailUpdate), GUEST_CELL(BMagic_ChargeImageUpdate),
    GUEST_CELL(BMagic_FlyingKickImageUpdate)};
u8 D_801F1640[2][2] ALIGNED(4) = {
    {0x04, 0x03},
    {0x03, 0x02}
};
