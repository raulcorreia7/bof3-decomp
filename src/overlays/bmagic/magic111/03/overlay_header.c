#include "magic111_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x191, {{GUEST_FN(BMagic_PrismStart), GUEST_FN(BMagic_PrismEnd), GUEST_FN(Effect_StartPlaying)}}};
