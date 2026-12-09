#include "magic151_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1AA,
    {{GUEST_FN(BMagic_AccessionInit), GUEST_FN(BMagic_AccessionTransformUpdate), GUEST_FN(BMagic_AccessionEnd)}}};
