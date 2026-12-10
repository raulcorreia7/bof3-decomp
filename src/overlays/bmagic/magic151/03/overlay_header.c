#include "magic151_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1AA,
    {{(Callback)BMagic_AccessionInit, (Callback)BMagic_AccessionTransformUpdate, (Callback)BMagic_AccessionEnd}}};
