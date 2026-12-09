#include "magic225_03.h"

/* D_801EEC04 */
BMagicTemptationModeHandlers g_BMagicTemptationModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_TemptationInit), GUEST_CELL(BMagic_TemptationSpawnActors),
     GUEST_CELL(BMagic_TemptationSpawnTargetEffects), GUEST_CELL(Effect_MarkDamagedOnZeroTick)}
};
