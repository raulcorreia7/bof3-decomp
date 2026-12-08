#include "magic002_00.h"

MagicModule                          g_BMagicModule = {0x145, {{(Callback)BMagic_OrbSpawn, (Callback)BMagic_OrbWait, (Callback)Effect_StartPlaying}}};
const SVECTOR g_BMagicOrbLightVector ALIGNED(4)     = {-2365, -2365, -2365, 0};
