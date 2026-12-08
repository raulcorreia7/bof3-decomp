#include "magic056_03.h"

MagicModule g_BMagicModule = {0x161, {{(Callback)BMagic_SacrificeInit, (Callback)BMagic_SacrificeEnd, (Callback)Effect_StartPlaying}}};
