#include "magic169_03.h"

Callback     g_BMagicEffectModeHandlers[1] ALIGNED(4)            = {(Callback)BMagic_BenedictionRunStep};
Callback     g_BMagicBenedictionMemberModeHandlers[1] ALIGNED(4) = {(Callback)Effect_DrawRings};
BattleEffect D_801F0424[80] ALIGNED(4)                           = {{0}};
