#include "magic046_03.h"

MagicModule                                         g_BMagicModule = {0x15A, {{(Callback)BMagic_FirebreathPlace, (Callback)BMagic_FirebreathSpawnMotes, (Callback)Effect_TickOnZeroTick}}};
BMagicBreathStepHandlers g_BMagicEffectStepHandlers ALIGNED(4)     = {{(Callback)BMagic_FirebreathEnemyStart, (Callback)Effect_AddActor, (Callback)Effect_End}};
