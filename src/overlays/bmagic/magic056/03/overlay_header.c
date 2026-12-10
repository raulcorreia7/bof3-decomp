#include "magic056_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x161, {{(Callback)BMagic_SacrificeInit, (Callback)BMagic_SacrificeEnd, (Callback)Effect_StartPlaying}}};
