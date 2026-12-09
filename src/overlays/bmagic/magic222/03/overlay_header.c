#include "magic222_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x1BB,
                              {{GUEST_FN(BMagic_CombustionInit), GUEST_FN(Effect_CountDownTimerQueueEffect),
                                GUEST_FN(Effect_MarkDamagedOnZeroTick)}}};
