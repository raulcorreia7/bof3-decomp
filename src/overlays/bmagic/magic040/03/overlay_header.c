#include "magic040_03.h"

MagicModule g_BMagicModule = {0x154, {{(Callback)BMagic_EnlightenStart, (Callback)BMagic_EnlightenApply, (Callback)Effect_StartOnZeroTick}}};
