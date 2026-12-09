#include "magic001_00.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x144,
    {{GUEST_CELL(BMagic_NueStompStart), GUEST_CELL(BMagic_NueStompEndWhenChildDone), GUEST_CELL(Effect_StartPlaying)}}};
