#include "magic001_00.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x144,
    {{(Callback)BMagic_NueStompStart, (Callback)BMagic_NueStompEndWhenChildDone, (Callback)Effect_StartPlaying}}};
