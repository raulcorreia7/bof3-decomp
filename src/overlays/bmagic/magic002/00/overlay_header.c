#include "magic002_00.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x145,
                              {{GUEST_FN(BMagic_OrbSpawn), GUEST_FN(BMagic_OrbWait), GUEST_FN(Effect_StartPlaying)}}};
/* D_801EEC10 */
const SVECTOR g_BMagicOrbLightVector ALIGNED(4) = {-2365, -2365, -2365, 0};
