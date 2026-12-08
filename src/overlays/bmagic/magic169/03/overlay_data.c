#include "magic169_03.h"

/* D_801F041C */
Callback     g_BMagicEffectModeHandlers[1] ALIGNED(4)            = {(Callback)BMagic_BenedictionRunStep};
/* D_801F0420 */
Callback     g_BMagicBenedictionMemberModeHandlers[1] ALIGNED(4) = {(Callback)Effect_DrawRings};
BattleEffect D_801F0424[80] ALIGNED(4)                           = {{0}};
