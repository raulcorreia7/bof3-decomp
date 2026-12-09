#include "magic048_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x15B,
                              {{GUEST_FN(BMagic_DreamBreathStart), GUEST_FN(Effect_CountDownTimerQueueEffect),
                                GUEST_FN(Effect_MarkDamagedOnZeroTick)}}};
