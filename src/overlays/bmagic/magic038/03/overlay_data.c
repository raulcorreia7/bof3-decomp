#include "magic038_03.h"

/* D_801EF9A4 */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4)   = {GUEST_CELL(BMagic_WarShoutMoteUpdate)};
/* D_801EF9A8 */
GuestCallback g_BMagicWarShoutMoteHandlers[1] ALIGNED(4) = {GUEST_CELL(BMagic_WarShoutSlotUpdate)};
GuestCallback D_801EF9AC[5] ALIGNED(4)  = {GUEST_CELL(BMagic_WarShoutMoteAppear), GUEST_CELL(BMagic_WarShoutMoteRise),
                                           GUEST_CELL(BMagic_WarShoutMoteCircle), GUEST_CELL(BMagic_WarShoutMoteFade),
                                           GUEST_CELL(Effect_TickDownAndClear)};
u8            D_801EF9C0[16] ALIGNED(4) = {0x00, 0x02, 0x04, 0x06, 0x08, 0x04, 0x02, 0x06,
                                           0x01, 0x03, 0x05, 0x07, 0x09, 0x03, 0x07, 0x07};
GuestCallback D_801EF9D0[2] ALIGNED(4)  = {GUEST_CELL(Effect_QueueEntry), GUEST_CELL(Effect_TickOnZeroTick)};
