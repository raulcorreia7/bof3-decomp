#include "magic052_03.h"

MagicModule g_BMagicModule = {0x15D, {{(Callback)BMagic_OvumStart, (Callback)BMagic_OvumSpawn, (Callback)BMagic_OvumEnd}}};
