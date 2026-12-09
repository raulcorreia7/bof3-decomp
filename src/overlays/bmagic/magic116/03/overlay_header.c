#include "magic116_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x195;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_UtmostAttackStart), GUEST_CELL(BMagic_UtmostAttackWaitCaster),
     GUEST_CELL(BMagic_UtmostAttackStream), GUEST_CELL(BMagic_UtmostAttackEnd)}
};
