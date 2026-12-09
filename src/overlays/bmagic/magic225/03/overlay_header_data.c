#include "magic225_03.h"

/* D_801EEC04 */
BMagicTemptationModeHandlers g_BMagicTemptationModeHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_TemptationInit), GUEST_FN(BMagic_TemptationSpawnActors),
     GUEST_FN(BMagic_TemptationSpawnTargetEffects), GUEST_FN(Effect_MarkDamagedOnZeroTick)}
};
