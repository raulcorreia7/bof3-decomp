#include "magic173_03.h"

u8       intimidate_data[4] ALIGNED(4)            = {0x02, 0x00, 0x06, 0x00};
/* D_801F0988 */
Callback g_BMagicEffectModeHandlers[2] ALIGNED(4) = {(Callback)BMagic_IntimidateStreakUpdate,
                                                     (Callback)BMagic_IntimidateImpactUpdate};
