#include "magic114_03.h"

static EMIModuleId s_BMagicModuleId                           = 0x193;
/* D_801EEC04 */
GuestCallback      g_BMagicFireWhipModeHandlers[7] ALIGNED(4) = {
    GUEST_CELL(BMagic_FireWhipStart),  GUEST_CELL(BMagic_FireWhipWaitTimer), GUEST_CELL(BMagic_FireWhipWaitCount),
    GUEST_CELL(BMagic_FireWhipLaunch), GUEST_CELL(BMagic_FireWhipRaysHold),  GUEST_CELL(BMagic_FireWhipCountdown),
    GUEST_CELL(Effect_WaitThenDamage)};
u8 D_801EEC20[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
