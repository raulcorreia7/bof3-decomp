#include "magic116_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x195;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_UtmostAttackStart), GUEST_FN(BMagic_UtmostAttackWaitCaster), GUEST_FN(BMagic_UtmostAttackStream),
     GUEST_FN(BMagic_UtmostAttackEnd)}
};
