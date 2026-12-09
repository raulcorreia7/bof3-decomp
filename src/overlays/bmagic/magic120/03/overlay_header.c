#include "magic120_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x198,
    {{GUEST_FN(BMagic_WhelpBreathInit), GUEST_FN(BMagic_WhelpBreathWaitGrown), GUEST_FN(Effect_PlayOnIdleTick)}}};
