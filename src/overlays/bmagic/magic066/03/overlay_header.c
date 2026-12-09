#include "magic066_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x16A, {{GUEST_FN(BMagic_TsunamiStart), GUEST_FN(BMagic_TsunamiRings), GUEST_FN(Effect_PlayOnIdleTick)}}};
