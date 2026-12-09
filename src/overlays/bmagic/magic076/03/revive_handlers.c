#include "magic076_03.h"

/* D_801EEC04 */
BMagicReviveStepHandlers g_BMagicReviveModeHandlers = {
    {GUEST_CELL(BMagic_ReviveStart), GUEST_CELL(Effect_PreparePalette), GUEST_CELL(Effect_BrightenPalette),
     GUEST_CELL(Effect_NextStep), GUEST_CELL(Effect_DarkenPalette), GUEST_CELL(Effect_MarkDamagedOnZeroTick)}
};
