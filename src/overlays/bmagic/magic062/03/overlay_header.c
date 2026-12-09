#include "magic062_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x166;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_CelerityStart, (Callback)Effect_ReplacePaletteFade, (Callback)Effect_BrightenPalette,
     (Callback)Effect_NextStep, (Callback)BMagic_CelerityApply, (Callback)BMagic_CelerityEnd}
};
