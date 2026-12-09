#include "magic056_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x161, {{GUEST_FN(BMagic_SacrificeInit), GUEST_FN(BMagic_SacrificeEnd), GUEST_FN(Effect_StartPlaying)}}};
