#include "magic008_00.h"

/* D_801F1BEC */
GuestCallback g_BMagicEffectModeHandlers[6] ALIGNED(4) = {
    GUEST_CELL(BMagic_SkillStrikeGrowRun),        GUEST_CELL(BMagic_SkillStrikeGlowRun),
    GUEST_CELL(BMagic_SkillStrikeEffectUpdate),   GUEST_CELL(BMagic_SkillStrikeDashRun),
    GUEST_CELL(BMagic_SkillStrikeTwoBlowsUpdate), GUEST_CELL(BMagic_SkillStrikeThreeBlowsRun)};
/* D_801F1C04 */
Offset2 g_BMagicSkillStrikeDashOffsets[3] ALIGNED(4) = {
    {0x2000, 0      },
    {0,      0x2000 },
    {0,      -0x2000},
};
