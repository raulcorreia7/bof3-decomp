#include "magic225_03.h"

BMagicTemptationModeHandlers g_BMagicTemptationModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_TemptationInit, (Callback)BMagic_TemptationSpawnActors, (Callback)BMagic_TemptationSpawnTargetEffects, (Callback)Effect_MarkDamagedOnZeroTick}};
