#include "magic104_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x18A;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_SiroccoStart), GUEST_CELL(BMagic_SiroccoWaitFirstRing), GUEST_CELL(BMagic_SiroccoSecondRing),
     GUEST_CELL(BMagic_SiroccoEnd)}
};
