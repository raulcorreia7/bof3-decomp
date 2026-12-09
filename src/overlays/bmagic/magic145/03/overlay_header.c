#include "magic145_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A7, {{GUEST_FN(BMagic_NotingStart), GUEST_FN(Effect_NextStepOnZeroTick), GUEST_FN(Effect_PlayOnce)}}};
