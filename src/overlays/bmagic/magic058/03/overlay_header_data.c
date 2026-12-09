#include "magic058_03.h"

/* D_801EEC04 */
BMagicSanctuaryStepHandlers g_BMagicSanctuaryStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SanctuaryStart), GUEST_CELL(BMagic_SanctuaryMessage), GUEST_CELL(BMagic_SanctuaryEnd)}
};
/* D_801EEC10 */
const BMagicSanctuaryStepHandlers g_BMagicSanctuaryWaveStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SanctuaryRingStart), GUEST_CELL(BMagic_SanctuaryWaveExpand),
     GUEST_CELL(Effect_TickDownAndClear)}
};
/* D_801EEC1C */
const BMagicSanctuaryStepHandlers g_BMagicSanctuaryRippleStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SanctuaryMoteWait), GUEST_CELL(BMagic_SanctuaryMoteSlow),
     GUEST_CELL(BMagic_SanctuaryRippleFade)}
};
