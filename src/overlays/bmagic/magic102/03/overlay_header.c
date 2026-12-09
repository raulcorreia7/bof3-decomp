#include "magic102_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x188;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_QuakeStart), GUEST_FN(BMagic_QuakeRumble), GUEST_FN(BMagic_QuakeHeave),
     GUEST_FN(BMagic_QuakeEnd)}
};
