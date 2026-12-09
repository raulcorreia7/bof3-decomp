#include "magic120_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x198,
    {{GUEST_CELL(BMagic_WhelpBreathInit), GUEST_CELL(BMagic_WhelpBreathWaitGrown), GUEST_CELL(Effect_PlayOnIdleTick)}}};
