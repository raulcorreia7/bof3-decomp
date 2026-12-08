#include "magic223_03.h"

MagicModule g_BMagicModule = {0x1BC, {{(Callback)BMagic_TempestStart, (Callback)Effect_RequestTargetOnTimerZero, (Callback)BMagic_TempestEnd}}};
