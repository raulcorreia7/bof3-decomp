#include "magic109_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x18F;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_SwirlStart), GUEST_FN(BMagic_SwirlGrow), GUEST_FN(BMagic_SwirlHold),
     GUEST_FN(BMagic_SwirlShrink)}
};
