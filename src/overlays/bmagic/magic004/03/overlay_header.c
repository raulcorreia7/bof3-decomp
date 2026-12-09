#include "magic004_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x147;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_ElementalStrikeStart), GUEST_FN(BMagic_ElementalStrikeTint), GUEST_FN(BMagic_ElementalStrikeHit),
     GUEST_FN(BMagic_ElementalStrikeFade), GUEST_FN(BMagic_ElementalStrikeEnd)}
};
