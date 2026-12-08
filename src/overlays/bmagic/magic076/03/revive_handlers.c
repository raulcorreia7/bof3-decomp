#include "magic076_03.h"

/* D_801EEC04 */
BMagicReviveStepHandlers g_BMagicReviveModeHandlers = {
    {BMagic_ReviveStart, Effect_PreparePalette, Effect_BrightenPalette, Effect_NextStep, Effect_DarkenPalette,
     Effect_MarkDamagedOnZeroTick}
};
