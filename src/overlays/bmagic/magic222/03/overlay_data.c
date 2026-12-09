#include "magic222_03.h"

/* D_801F0D54 */
GuestCallback g_BMagicEffectModeHandlers[4] ALIGNED(4) = {
    GUEST_CELL(BMagic_CombustionActorUpdate), GUEST_CELL(BMagic_CombustionShadowUpdate),
    GUEST_CELL(BMagic_CombustionSparkUpdate), GUEST_CELL(BMagic_CombustionWaveUpdate)};
