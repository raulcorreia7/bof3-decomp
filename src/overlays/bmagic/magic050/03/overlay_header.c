#include "magic050_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x15C,
    {{GUEST_CELL(BMagic_PollenStart), GUEST_CELL(BMagic_PollenSounds), GUEST_CELL(Effect_MarkDamagedOnZeroTick)}}};
