#include "magic050_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x15C, {{GUEST_FN(BMagic_PollenStart), GUEST_FN(BMagic_PollenSounds), GUEST_FN(Effect_MarkDamagedOnZeroTick)}}};
