#include "magic173_03.h"

u8            intimidate_data[4] ALIGNED(4)            = {0x02, 0x00, 0x06, 0x00};
/* D_801F0988 */
GuestCallback g_BMagicEffectModeHandlers[2] ALIGNED(4) = {GUEST_CELL(BMagic_IntimidateStreakUpdate),
                                                          GUEST_CELL(BMagic_IntimidateImpactUpdate)};
