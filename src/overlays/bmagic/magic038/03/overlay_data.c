#include "magic038_03.h"

/* D_801EF9A4 */
Callback g_BMagicEffectModeHandlers[1] ALIGNED(4)   = {(Callback)BMagic_WarShoutMoteUpdate};
/* D_801EF9A8 */
Callback g_BMagicWarShoutMoteHandlers[1] ALIGNED(4) = {(Callback)BMagic_WarShoutSlotUpdate};
Callback D_801EF9AC[5] ALIGNED(4)  = {(Callback)BMagic_WarShoutMoteAppear, (Callback)BMagic_WarShoutMoteRise,
                                      (Callback)BMagic_WarShoutMoteCircle, (Callback)BMagic_WarShoutMoteFade,
                                      (Callback)Effect_TickDownAndClear};
u8       D_801EF9C0[16] ALIGNED(4) = {0x00, 0x02, 0x04, 0x06, 0x08, 0x04, 0x02, 0x06,
                                      0x01, 0x03, 0x05, 0x07, 0x09, 0x03, 0x07, 0x07};
Callback D_801EF9D0[2] ALIGNED(4)  = {(Callback)Effect_QueueEntry, (Callback)Effect_TickOnZeroTick};
