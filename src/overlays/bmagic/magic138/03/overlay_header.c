#include "magic138_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A4, {{GUEST_FN(BMagic_MainCannonStart), GUEST_FN(BMagic_MainCannonFire), GUEST_FN(BMagic_MainCannonEnd)}}};
