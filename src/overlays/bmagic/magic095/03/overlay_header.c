#include "magic095_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x181, {{(Callback)BMagic_IceblastStart, (Callback)BMagic_IceblastChill, (Callback)BMagic_IceblastRise}}};
Callback    D_801EEC10[2] ALIGNED(4) = {(Callback)BMagic_IceblastSink, (Callback)BMagic_IceblastEnd};
