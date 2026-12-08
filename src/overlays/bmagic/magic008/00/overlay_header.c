#include "magic008_00.h"

/* D_801EEC00 */
MagicModule g_BMagicModule                                                   = {0x14F, {{(Callback)BMagic_SkillStrikeGrowInit, (Callback)BMagic_SkillStrikeRecover, (Callback)Effect_StartPlaying}}};
Callback    D_801EEC10[1] ALIGNED(4)                                         = {(Callback)Effect_PlayOnce};
/* D_801EEC14 */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeGlowModeHandlers ALIGNED(4) = {{(Callback)BMagic_SkillStrikeGlowInit, (Callback)BMagic_SkillStrikeGlowEnd, (Callback)Effect_PlayOnce}};
/* D_801EEC20 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeDashModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeDashInit, (Callback)BMagic_SkillStrikeDashEnd, (Callback)Effect_StartPlaying_801EF728, (Callback)Effect_PlayOnce}};
/* D_801EEC30 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeSurgeModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeTwoBlowsInit, (Callback)BMagic_SkillStrikeTwoBlowsEnd, (Callback)Effect_StartPlaying_801EFA40, (Callback)Effect_PlayOnce}};
/* D_801EEC40 */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeThreeBlowsStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeThreeBlowsInit, (Callback)BMagic_SkillStrikeThreeBlowsEnd, (Callback)Effect_StartPlaying_801EFCFC}};
/* D_801EEC4C */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeModeHandlers ALIGNED(4) = {{(Callback)BMagic_SkillStrikeInit, (Callback)BMagic_SkillStrikeSpawnFollowUp, (Callback)Effect_StartOnZeroTick}};
Callback skill_strike_data[6] ALIGNED(4)                                 = {(Callback)BMagic_SkillStrikeGrowStart, (Callback)BMagic_SkillStrikeGrowScaleUp,   (Callback)BMagic_SkillStrikeGrowStrike,
                                                                            (Callback)BMagic_SkillStrikeGrowWait,  (Callback)BMagic_SkillStrikeGrowScaleDown, (Callback)Effect_End};
Callback skill_strike_data_2[5] ALIGNED(4)                               = {(Callback)BMagic_SkillStrikeGlowStart, (Callback)BMagic_SkillStrikeGlowBrighten, (Callback)BMagic_SkillStrikeGlowStrike,
                                                                            (Callback)BMagic_SkillStrikeGlowWait, (Callback)BMagic_SkillStrikeGlowDim};
/* D_801EEC84 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeEffectStart, (Callback)BMagic_SkillStrikeEffectSwing, (Callback)BMagic_SkillStrikeEffectHit, (Callback)BMagic_SkillStrikeEffectEnd}};
/* D_801EEC94 */
BMagicSkillStrikeSequenceStepHandlers g_BMagicSkillStrikeDashStepHandlers     ALIGNED(4) = {{(Callback)BMagic_SkillStrikeDashStart, (Callback)BMagic_SkillStrikeDashFlicker,
                                                                                             (Callback)BMagic_SkillStrikeDashStrike, (Callback)BMagic_SkillStrikeDashWait,
                                                                                             (Callback)BMagic_SkillStrikeDashFade, (Callback)Effect_End_801F1274}};
/* D_801EECAC */
BMagicSkillStrikeTwoBlowsStepHandlers g_BMagicSkillStrikeTwoBlowsStepHandlers ALIGNED(4) = {
    {(Callback)Effect_SetDuration, (Callback)BMagic_SkillStrikeTwoBlowsStrike, (Callback)BMagic_SkillStrikeTwoBlowsWait, (Callback)BMagic_SkillStrikeTwoBlowsHit,
     (Callback)BMagic_SkillStrikeTwoBlowsStrike, (Callback)BMagic_SkillStrikeTwoBlowsWait, (Callback)Effect_End_801F16E8}};
Callback skill_strike_data_3[10] ALIGNED(4) = {(Callback)Effect_SetDuration_801F17BC,        (Callback)BMagic_SkillStrikeThreeBlowsStrike,
                                               (Callback)BMagic_SkillStrikeThreeBlowsWait,   (Callback)BMagic_SkillStrikeThreeBlowsHit,
                                               (Callback)BMagic_SkillStrikeThreeBlowsStrike, (Callback)BMagic_SkillStrikeThreeBlowsWait,
                                               (Callback)BMagic_SkillStrikeThreeBlowsHit,    (Callback)BMagic_SkillStrikeThreeBlowsStrike,
                                               (Callback)BMagic_SkillStrikeThreeBlowsWait,   (Callback)Effect_End_801F1BCC};
