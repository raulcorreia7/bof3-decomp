#include "magic151_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1AA,
    {{GUEST_CELL(BMagic_AccessionInit), GUEST_CELL(BMagic_AccessionTransformUpdate), GUEST_CELL(BMagic_AccessionEnd)}}};
