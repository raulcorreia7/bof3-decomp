#include "magic048_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x15B,
                              {{GUEST_CELL(BMagic_DreamBreathStart), GUEST_CELL(Effect_CountDownTimerQueueEffect),
                                GUEST_CELL(Effect_MarkDamagedOnZeroTick)}}};
