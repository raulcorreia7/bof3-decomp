#include "magic083_03.h"

GuestCallback D_801F0F04[1] ALIGNED(4)          = {GUEST_CELL(BMagic_ShieldGemUpdate)};
GuestCallback D_801F0F08[5] ALIGNED(4)          = {GUEST_CELL(Effect_LaunchFromRing), GUEST_CELL(BMagic_ShieldGemRise),
                                                   GUEST_CELL(BMagic_ShieldGemFall), GUEST_CELL(BMagic_ShieldGemSpinUp),
                                                   GUEST_CELL(BMagic_ShieldGemOrbit)};
/* D_801F0F1C */
BattleEffect  g_BMagicShieldGems[24] ALIGNED(4) = {{0}};
