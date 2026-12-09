#include "magic076_03.h"

/* D_801EEC04 */
BMagicReviveStepHandlers g_BMagicReviveModeHandlers = {
    {GUEST_FN(BMagic_ReviveStart), GUEST_FN(Effect_PreparePalette), GUEST_FN(Effect_BrightenPalette),
     GUEST_FN(Effect_NextStep), GUEST_FN(Effect_DarkenPalette), GUEST_FN(Effect_MarkDamagedOnZeroTick)}
};
