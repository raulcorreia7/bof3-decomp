#include "magic161_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1AE, {{GUEST_FN(BMagic_TimedBlowStart), GUEST_FN(BMagic_TimedBlowWait), GUEST_FN(Effect_StartPlaying)}}};
