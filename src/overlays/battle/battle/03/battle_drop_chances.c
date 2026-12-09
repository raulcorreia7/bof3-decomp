#include "battle_03.h"

/* Overlay head .data, 0x801D0CB8..0x801D0F0C: the drop chances and the
 * queued-slot dispatch tables (mode, type and sub-type handlers). */

/* In-overlay dispatch targets (split assembly units). */

/* D_801D0CB8 */
DropChances g_BattleDropChances = {
    0x00, 0x00, 0x01, 0x03, 0x07, 0x1F, 0x7F, 0xFF,
};

/* 0x801D0CC0: the queued slot's mode (+0x06, stored by Battle_AllocEffect)
 * selects one of these four effect handlers; Battle_UpdateEffects copies the
 * table and dispatches for every active slot. */
/* D_801D0CC0 */
ModeHandlers4 g_BattleEffectModeHandlers = {
    GUEST_CELL(Battle_RunBattlerEffect),
    GUEST_CELL(Battle_RunMagicEffect),
    GUEST_CELL(Battle_RunActionEffect),
    GUEST_CELL(Battle_RunBossEffect),
};

/* 0x801D0CD0: mode 0 handler (Battle_RunBattlerEffect) dispatches the queued
 * slot's effect_type (+0x05) here; 19 handlers, indices 0..0x12. */
/* D_801D0CD0 */
BattleBattlerEffectStepHandlers g_BattleBattlerEffectStepHandlers = {
    GUEST_CELL(Battle_DoNothing_801E5AEC),
    GUEST_CELL(Battle_UpdateDamageNumber),
    GUEST_CELL(Battle_UpdateScreenFlash),
    GUEST_CELL(Battle_UpdatePoseActor),
    GUEST_CELL(Battle_UpdateScreenFade),
    GUEST_CELL(Battle_DispatchScreenEffectMode),
    GUEST_CELL(Battle_UpdateAilmentActor),
    GUEST_CELL(Battle_UpdateBattlerGhost),
    GUEST_CELL(func_800C2FF4),
    GUEST_CELL(Battle_RunGeneIcon),
    GUEST_CELL(func_800AD69C),
    GUEST_CELL(Battle_DispatchAilmentMode),
    GUEST_CELL(Battle_UpdateFormChange),
    GUEST_CELL(func_800AD9CC),
    GUEST_CELL(Battle_RunCommandGridIcon),
    GUEST_CELL(Battle_UpdateJumpAttack),
    GUEST_CELL(func_800A8C60),
    GUEST_CELL(Battle_UpdateFormRestore),
    GUEST_CELL(Battle_UpdateAfterimage),
};

/* 0x801D0D1C: mode 1 handler (Battle_RunMagicEffect) dispatches the queued
 * slot's effect_type (+0x05) here; 110 handlers; BMagicEffectType names the used indices. */
/* D_801D0D1C */
BattleMagicEffectStepHandlers g_BattleMagicEffectStepHandlers = {
    GUEST_CELL(Battle_DoNothing_801E5AEC),
    GUEST_CELL(func_801EF2CC),
    GUEST_CELL(func_800AE788),
    GUEST_CELL(func_801EF75C),
    GUEST_CELL(func_801EEF08),
    GUEST_CELL(func_801EF56C),
    GUEST_CELL(func_801EEE00),
    GUEST_CELL(func_801EF774),
    GUEST_CELL(func_801EF210),
    GUEST_CELL(func_801EEFDC),
    GUEST_CELL(func_801EEE58),
    GUEST_CELL(func_801EF09C),
    GUEST_CELL(func_801EF16C),
    GUEST_CELL(func_801EEEE4),
    GUEST_CELL(func_801EEF84),
    GUEST_CELL(func_801EF010),
    GUEST_CELL(func_801EF3F8),
    GUEST_CELL(func_801EEEBC),
    GUEST_CELL(func_801EFF44),
    GUEST_CELL(func_801EF2D0),
    GUEST_CELL(func_801EEF84),
    GUEST_CELL(func_801EEE4C),
    GUEST_CELL(func_801EEF74),
    GUEST_CELL(func_801F0018),
    GUEST_CELL(func_801EEDF0),
    GUEST_CELL(func_801EEDA0),
    GUEST_CELL(func_801EED7C),
    GUEST_CELL(func_801EF310),
    GUEST_CELL(func_801EF73C),
    GUEST_CELL(func_801EF278),
    GUEST_CELL(func_801EEE70),
    GUEST_CELL(func_801F0250),
    GUEST_CELL(func_801EF4E0),
    GUEST_CELL(func_801EF014),
    GUEST_CELL(func_801EF108),
    GUEST_CELL(func_801EF9E4),
    GUEST_CELL(func_801EEF9C),
    GUEST_CELL(func_801EEFF4),
    GUEST_CELL(func_801EEFB0),
    GUEST_CELL(func_801EF0A8),
    GUEST_CELL(func_801EF000),
    GUEST_CELL(func_801EEFD0),
    GUEST_CELL(func_801EF0DC),
    GUEST_CELL(func_801EED98),
    GUEST_CELL(func_801EF158),
    GUEST_CELL(func_801EEEC8),
    GUEST_CELL(func_801EF398),
    GUEST_CELL(func_801EEF6C),
    GUEST_CELL(Battle_NextLevelUpMember),
    GUEST_CELL(func_801EEEA4),
    GUEST_CELL(func_801EEF70),
    GUEST_CELL(func_801EEF78),
    GUEST_CELL(func_801EEF74),
    GUEST_CELL(func_801EED70),
    GUEST_CELL(func_801EEE9C),
    GUEST_CELL(func_801EEFF8),
    GUEST_CELL(func_801EEE5C),
    GUEST_CELL(func_801EEE90),
    GUEST_CELL(func_801EF78C),
    GUEST_CELL(func_801EEF64),
    GUEST_CELL(func_801EEF48),
    GUEST_CELL(func_801EF190),
    GUEST_CELL(func_801EEDA4),
    GUEST_CELL(func_801EEF30),
    GUEST_CELL(func_801EF1E0),
    GUEST_CELL(func_801EF02C),
    GUEST_CELL(func_801EF014),
    GUEST_CELL(Battle_UpdateEffectMode),
    GUEST_CELL(func_801EF9F0),
    GUEST_CELL(func_801EF20C),
    GUEST_CELL(func_801EF8CC),
    GUEST_CELL(func_801EF2D8),
    GUEST_CELL(func_800AE4D0),
    GUEST_CELL(func_801EEFD8),
    GUEST_CELL(func_801EF4C4),
    GUEST_CELL(func_801EEFD4),
    GUEST_CELL(func_801EEEA0),
    GUEST_CELL(func_801EF080),
    GUEST_CELL(func_801EEED0),
    GUEST_CELL(func_801EFAB8),
    GUEST_CELL(func_801EEE94),
    GUEST_CELL(func_801EEE38),
    GUEST_CELL(func_801EF0C0),
    GUEST_CELL(func_801EEE04),
    GUEST_CELL(func_801EEF3C),
    GUEST_CELL(func_801EF1B0),
    GUEST_CELL(func_801EEF60),
    GUEST_CELL(func_801EEFF8),
    GUEST_CELL(func_801EEDE4),
    GUEST_CELL(func_801EF0D0),
    GUEST_CELL(func_801EEE68),
    GUEST_CELL(func_801EF268),
    GUEST_CELL(func_801EEEC0),
    GUEST_CELL(func_800C1D30),
    GUEST_CELL(func_801EF064),
    GUEST_CELL(func_801EF004),
    GUEST_CELL(Battle_AdvanceUIModeOnPress),
    GUEST_CELL(func_801EEF78),
    GUEST_CELL(func_801EF330),
    GUEST_CELL(func_801EF00C),
    GUEST_CELL(func_801EF114),
    GUEST_CELL(func_801EF2D8),
    GUEST_CELL(func_801EEED4),
    GUEST_CELL(func_801EEE18),
    GUEST_CELL(func_801EEF30),
    GUEST_CELL(func_801EF668),
    GUEST_CELL(func_801EEF80),
    GUEST_CELL(func_801EEFC0),
    GUEST_CELL(func_801EEE2C),
    GUEST_CELL(func_801EF04C),
};

/* 0x801D0ED4: mode 3 handler (Battle_RunBossEffect) dispatches the queued
 * slot's effect_type (+0x05) here; eight handlers. */
/* D_801D0ED4 */
StepHandlers8 g_BattleBossEffectStepHandlers = {
    GUEST_CELL(Battle_DoNothing_801E5AEC),
    GUEST_CELL(func_801EEE64),
    GUEST_CELL(func_800C1BEC),
    GUEST_CELL(func_800C1EA0),
    GUEST_CELL(func_800C1D54),
    GUEST_CELL(func_800C26D4),
    GUEST_CELL(func_800C1E2C),
    GUEST_CELL(func_800C1AA8),
};

/* 0x801D0EF4 */
/* D_801D0EF4 */
StepHandlers5 g_BattleDamageNumberStepHandlers = {
    GUEST_CELL(Battle_StartDamageNumber),  GUEST_CELL(Battle_HoldDamageNumber), GUEST_CELL(Battle_RiseDamageNumber),
    GUEST_CELL(Battle_BounceDamageNumber), GUEST_CELL(Battle_EndDamageNumber),
};

static u8 s_gap_801D0F08[4] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
