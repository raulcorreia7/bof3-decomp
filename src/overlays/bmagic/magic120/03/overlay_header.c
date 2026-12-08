#include "magic120_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x198,
    {{(Callback)BMagic_WhelpBreathInit, (Callback)BMagic_WhelpBreathWaitGrown, (Callback)Effect_PlayOnIdleTick}}};
