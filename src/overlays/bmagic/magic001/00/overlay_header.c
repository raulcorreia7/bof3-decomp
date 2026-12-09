#include "magic001_00.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x144,
    {{GUEST_FN(BMagic_NueStompStart), GUEST_FN(BMagic_NueStompEndWhenChildDone), GUEST_FN(Effect_StartPlaying)}}};
