#include "magic008_00.h"

/* D_801F1BEC */
Callback g_BMagicEffectModeHandlers[6] ALIGNED(4) = {(Callback)BMagic_SkillStrikeGrowRun, (Callback)BMagic_SkillStrikeGlowRun,        (Callback)BMagic_SkillStrikeEffectUpdate,
                                                     (Callback)BMagic_SkillStrikeDashRun, (Callback)BMagic_SkillStrikeTwoBlowsUpdate, (Callback)BMagic_SkillStrikeThreeBlowsRun};
u8       skill_strike_data_4[24] ALIGNED(4)       = {0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0xFF, 0xFF};
