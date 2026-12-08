#include "magic161_03.h"

MagicModule g_BMagicModule = {0x1AE, {{(Callback)BMagic_TimedBlowStart, (Callback)BMagic_TimedBlowWait, (Callback)Effect_StartPlaying}}};
