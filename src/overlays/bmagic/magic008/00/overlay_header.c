#include "magic008_00.h"

static EMIModuleId                                                s_BMagicModuleId = 0x14F;
/* D_801EEC04 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeGrowModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_SkillStrikeGrowInit), GUEST_FN(BMagic_SkillStrikeRecover), GUEST_FN(Effect_StartPlaying),
     GUEST_FN(Effect_PlayOnce)}
};
/* D_801EEC14 */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeGlowModeHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeGlowInit), GUEST_FN(BMagic_SkillStrikeGlowEnd), GUEST_FN(Effect_PlayOnce)}
};
/* D_801EEC20 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeDashModeHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeDashInit), GUEST_FN(BMagic_SkillStrikeDashEnd), GUEST_FN(Effect_StartPlaying_801EF728),
     GUEST_FN(Effect_PlayOnce)}
};
/* D_801EEC30 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeSurgeModeHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeTwoBlowsInit), GUEST_FN(BMagic_SkillStrikeTwoBlowsEnd),
     GUEST_FN(Effect_StartPlaying_801EFA40), GUEST_FN(Effect_PlayOnce)}
};
/* D_801EEC40 */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeThreeBlowsStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeThreeBlowsInit), GUEST_FN(BMagic_SkillStrikeThreeBlowsEnd),
     GUEST_FN(Effect_StartPlaying_801EFCFC)}
};
/* D_801EEC4C */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeModeHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeInit), GUEST_FN(BMagic_SkillStrikeSpawnFollowUp), GUEST_FN(Effect_StartOnZeroTick)}
};
/* D_801EEC58 */
BMagicSkillStrikeSequenceStepHandlers g_BMagicSkillStrikeGrowStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeGrowStart), GUEST_FN(BMagic_SkillStrikeGrowScaleUp),
     GUEST_FN(BMagic_SkillStrikeGrowStrike), GUEST_FN(BMagic_SkillStrikeGrowWait),
     GUEST_FN(BMagic_SkillStrikeGrowScaleDown), GUEST_FN(Effect_End)}
};
/* D_801EEC70 */
BMagicSkillStrikeGlowStepHandlers g_BMagicSkillStrikeGlowStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeGlowStart), GUEST_FN(BMagic_SkillStrikeGlowBrighten),
     GUEST_FN(BMagic_SkillStrikeGlowStrike), GUEST_FN(BMagic_SkillStrikeGlowWait),
     GUEST_FN(BMagic_SkillStrikeGlowDim)}
};
/* D_801EEC84 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeEffectStart), GUEST_FN(BMagic_SkillStrikeEffectSwing),
     GUEST_FN(BMagic_SkillStrikeEffectHit), GUEST_FN(BMagic_SkillStrikeEffectEnd)}
};
/* D_801EEC94 */
BMagicSkillStrikeSequenceStepHandlers g_BMagicSkillStrikeDashStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SkillStrikeDashStart), GUEST_FN(BMagic_SkillStrikeDashFlicker),
     GUEST_FN(BMagic_SkillStrikeDashStrike), GUEST_FN(BMagic_SkillStrikeDashWait), GUEST_FN(BMagic_SkillStrikeDashFade),
     GUEST_FN(Effect_End_801F1274)}
};
/* D_801EECAC */
BMagicSkillStrikeTwoBlowsStepHandlers g_BMagicSkillStrikeTwoBlowsStepHandlers ALIGNED(4) = {
    {GUEST_FN(Effect_SetDuration), GUEST_FN(BMagic_SkillStrikeTwoBlowsStrike), GUEST_FN(BMagic_SkillStrikeTwoBlowsWait),
     GUEST_FN(BMagic_SkillStrikeTwoBlowsHit), GUEST_FN(BMagic_SkillStrikeTwoBlowsStrike),
     GUEST_FN(BMagic_SkillStrikeTwoBlowsWait), GUEST_FN(Effect_End_801F16E8)}
};
/* D_801EECC8 */
BMagicSkillStrikeThreeBlowsStepHandlers g_BMagicSkillStrikeComboStepHandlers ALIGNED(4) = {
    {GUEST_FN(Effect_SetDuration_801F17BC), GUEST_FN(BMagic_SkillStrikeThreeBlowsStrike),
     GUEST_FN(BMagic_SkillStrikeThreeBlowsWait), GUEST_FN(BMagic_SkillStrikeThreeBlowsHit),
     GUEST_FN(BMagic_SkillStrikeThreeBlowsStrike), GUEST_FN(BMagic_SkillStrikeThreeBlowsWait),
     GUEST_FN(BMagic_SkillStrikeThreeBlowsHit), GUEST_FN(BMagic_SkillStrikeThreeBlowsStrike),
     GUEST_FN(BMagic_SkillStrikeThreeBlowsWait), GUEST_FN(Effect_End_801F1BCC)}
};
