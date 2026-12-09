#include "magic058_03.h"

/* D_801EEC04 */
BMagicSanctuaryStepHandlers g_BMagicSanctuaryStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SanctuaryStart), GUEST_FN(BMagic_SanctuaryMessage), GUEST_FN(BMagic_SanctuaryEnd)}
};
/* D_801EEC10 */
const BMagicSanctuaryStepHandlers g_BMagicSanctuaryWaveStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SanctuaryRingStart), GUEST_FN(BMagic_SanctuaryWaveExpand), GUEST_FN(Effect_TickDownAndClear)}
};
/* D_801EEC1C */
const BMagicSanctuaryStepHandlers g_BMagicSanctuaryRippleStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SanctuaryMoteWait), GUEST_FN(BMagic_SanctuaryMoteSlow), GUEST_FN(BMagic_SanctuaryRippleFade)}
};
