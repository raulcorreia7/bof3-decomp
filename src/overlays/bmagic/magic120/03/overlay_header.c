#include "magic120_03.h"

MagicModule g_BMagicModule = {0x198, {{(Callback)BMagic_WhelpBreathInit, (Callback)BMagic_WhelpBreathWaitGrown, (Callback)Effect_PlayOnIdleTick}}};
