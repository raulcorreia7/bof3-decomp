#include "magic062_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x166;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_CelerityStart), GUEST_CELL(Effect_ReplacePaletteFade), GUEST_CELL(Effect_BrightenPalette),
     GUEST_CELL(Effect_NextStep), GUEST_CELL(BMagic_CelerityApply), GUEST_CELL(BMagic_CelerityEnd)}
};
