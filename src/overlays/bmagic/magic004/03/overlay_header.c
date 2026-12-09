#include "magic004_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x147;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_ElementalStrikeStart, (Callback)BMagic_ElementalStrikeTint, (Callback)BMagic_ElementalStrikeHit,
     (Callback)BMagic_ElementalStrikeFade, (Callback)BMagic_ElementalStrikeEnd}
};
