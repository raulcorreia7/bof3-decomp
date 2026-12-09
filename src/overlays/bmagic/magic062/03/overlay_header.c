#include "magic062_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x166;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_CelerityStart), GUEST_FN(Effect_ReplacePaletteFade), GUEST_FN(Effect_BrightenPalette),
     GUEST_FN(Effect_NextStep), GUEST_FN(BMagic_CelerityApply), GUEST_FN(BMagic_CelerityEnd)}
};
