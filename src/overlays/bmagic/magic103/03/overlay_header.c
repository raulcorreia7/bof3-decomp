#include "magic103_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x189,
                              {{GUEST_FN(BMagic_SimoonInit), GUEST_FN(Effect_Hit), GUEST_FN(Effect_StartPlaying)}}};
