#include "magic151_03.h"

MagicModule g_BMagicModule = {0x1AA, {{(Callback)BMagic_AccessionInit, (Callback)BMagic_AccessionTransformUpdate, (Callback)BMagic_AccessionEnd}}};
