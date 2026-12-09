#include "magic104_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x18A;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_SiroccoStart), GUEST_FN(BMagic_SiroccoWaitFirstRing), GUEST_FN(BMagic_SiroccoSecondRing),
     GUEST_FN(BMagic_SiroccoEnd)}
};
