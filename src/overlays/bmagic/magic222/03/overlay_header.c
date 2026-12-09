#include "magic222_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x1BB,
                              {{GUEST_CELL(BMagic_CombustionInit), GUEST_CELL(Effect_CountDownTimerQueueEffect),
                                GUEST_CELL(Effect_MarkDamagedOnZeroTick)}}};
