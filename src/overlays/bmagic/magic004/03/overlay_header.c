#include "magic004_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x147;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_ElementalStrikeStart), GUEST_CELL(BMagic_ElementalStrikeTint),
     GUEST_CELL(BMagic_ElementalStrikeHit), GUEST_CELL(BMagic_ElementalStrikeFade),
     GUEST_CELL(BMagic_ElementalStrikeEnd)}
};
