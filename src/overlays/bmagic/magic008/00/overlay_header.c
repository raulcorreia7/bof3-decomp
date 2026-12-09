#include "magic008_00.h"

static EMIModuleId                                                s_BMagicModuleId = 0x14F;
/* D_801EEC04 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeGrowModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_SkillStrikeGrowInit), GUEST_CELL(BMagic_SkillStrikeRecover), GUEST_CELL(Effect_StartPlaying),
     GUEST_CELL(Effect_PlayOnce)}
};
/* D_801EEC14 */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeGlowModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeGlowInit), GUEST_CELL(BMagic_SkillStrikeGlowEnd), GUEST_CELL(Effect_PlayOnce)}
};
/* D_801EEC20 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeDashModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeDashInit), GUEST_CELL(BMagic_SkillStrikeDashEnd),
     GUEST_CELL(Effect_StartPlaying_801EF728), GUEST_CELL(Effect_PlayOnce)}
};
/* D_801EEC30 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeSurgeModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeTwoBlowsInit), GUEST_CELL(BMagic_SkillStrikeTwoBlowsEnd),
     GUEST_CELL(Effect_StartPlaying_801EFA40), GUEST_CELL(Effect_PlayOnce)}
};
/* D_801EEC40 */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeThreeBlowsStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeThreeBlowsInit), GUEST_CELL(BMagic_SkillStrikeThreeBlowsEnd),
     GUEST_CELL(Effect_StartPlaying_801EFCFC)}
};
/* D_801EEC4C */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeInit), GUEST_CELL(BMagic_SkillStrikeSpawnFollowUp),
     GUEST_CELL(Effect_StartOnZeroTick)}
};
/* D_801EEC58 */
BMagicSkillStrikeSequenceStepHandlers g_BMagicSkillStrikeGrowStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeGrowStart), GUEST_CELL(BMagic_SkillStrikeGrowScaleUp),
     GUEST_CELL(BMagic_SkillStrikeGrowStrike), GUEST_CELL(BMagic_SkillStrikeGrowWait),
     GUEST_CELL(BMagic_SkillStrikeGrowScaleDown), GUEST_CELL(Effect_End)}
};
/* D_801EEC70 */
BMagicSkillStrikeGlowStepHandlers g_BMagicSkillStrikeGlowStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeGlowStart), GUEST_CELL(BMagic_SkillStrikeGlowBrighten),
     GUEST_CELL(BMagic_SkillStrikeGlowStrike), GUEST_CELL(BMagic_SkillStrikeGlowWait),
     GUEST_CELL(BMagic_SkillStrikeGlowDim)}
};
/* D_801EEC84 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeEffectStart), GUEST_CELL(BMagic_SkillStrikeEffectSwing),
     GUEST_CELL(BMagic_SkillStrikeEffectHit), GUEST_CELL(BMagic_SkillStrikeEffectEnd)}
};
/* D_801EEC94 */
BMagicSkillStrikeSequenceStepHandlers g_BMagicSkillStrikeDashStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SkillStrikeDashStart), GUEST_CELL(BMagic_SkillStrikeDashFlicker),
     GUEST_CELL(BMagic_SkillStrikeDashStrike), GUEST_CELL(BMagic_SkillStrikeDashWait),
     GUEST_CELL(BMagic_SkillStrikeDashFade), GUEST_CELL(Effect_End_801F1274)}
};
/* D_801EECAC */
BMagicSkillStrikeTwoBlowsStepHandlers g_BMagicSkillStrikeTwoBlowsStepHandlers ALIGNED(4) = {
    {GUEST_CELL(Effect_SetDuration), GUEST_CELL(BMagic_SkillStrikeTwoBlowsStrike),
     GUEST_CELL(BMagic_SkillStrikeTwoBlowsWait), GUEST_CELL(BMagic_SkillStrikeTwoBlowsHit),
     GUEST_CELL(BMagic_SkillStrikeTwoBlowsStrike), GUEST_CELL(BMagic_SkillStrikeTwoBlowsWait),
     GUEST_CELL(Effect_End_801F16E8)}
};
/* D_801EECC8 */
BMagicSkillStrikeThreeBlowsStepHandlers g_BMagicSkillStrikeComboStepHandlers ALIGNED(4) = {
    {GUEST_CELL(Effect_SetDuration_801F17BC), GUEST_CELL(BMagic_SkillStrikeThreeBlowsStrike),
     GUEST_CELL(BMagic_SkillStrikeThreeBlowsWait), GUEST_CELL(BMagic_SkillStrikeThreeBlowsHit),
     GUEST_CELL(BMagic_SkillStrikeThreeBlowsStrike), GUEST_CELL(BMagic_SkillStrikeThreeBlowsWait),
     GUEST_CELL(BMagic_SkillStrikeThreeBlowsHit), GUEST_CELL(BMagic_SkillStrikeThreeBlowsStrike),
     GUEST_CELL(BMagic_SkillStrikeThreeBlowsWait), GUEST_CELL(Effect_End_801F1BCC)}
};
