#include "magic169_03.h"

/* D_801F041C */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4)            = {GUEST_CELL(BMagic_BenedictionRunStep)};
/* D_801F0420 */
GuestCallback g_BMagicBenedictionMemberModeHandlers[1] ALIGNED(4) = {GUEST_CELL(Effect_DrawRings)};
BattleEffect  D_801F0424[80] ALIGNED(4)                           = {{0}};
