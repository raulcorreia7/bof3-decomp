#include "battle_03.h"

/* Battle/03's retail .data, 0x801EABB8..0x801ED9D0, in address order.
 * The dispatch tables name their in-overlay targets; a target outside this
 * overlay (the exe and the boss overlay at 0x800C0000) stays an address
 * literal.  The runtime work areas are all zero in the retail image and stay
 * explicitly initialised so they keep their place in .data.  A span that no
 * declared type describes is one s_gap container; its interior D_ names stay
 * address-named views that the linker pins. */

/* In-overlay dispatch targets (split assembly units). */

/* 0x801EABB8 */
/* D_801EABB8 */
GuestCallback g_BattleCommandStepHandlers[5] = {
    GUEST_CELL(Battle_StartCommands),      GUEST_CELL(Battle_NextCommandMember), GUEST_CELL(Battle_ReadCommandMenu),
    GUEST_CELL(Battle_UpdateCommandPanel), GUEST_CELL(Battle_RunCommand),
};

/* 0x801EABCC */
u16 D_801EABCC[6] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0004, 0x0008,
};

/* 0x801EABD8 */
/* D_801EABD8 */
GuestCallback g_BattleCommandPanelSubStepHandlers[3] = {
    GUEST_CELL(Battle_ShrinkCommandPanel),
    GUEST_CELL(Battle_DrawEntrances),
    GUEST_CELL(Battle_GrowCommandPanel),
};

/* 0x801EABE4 */
/* D_801EABE4 */
GuestCallback g_BattleRunCommandSubStepHandlers[8] = {
    GUEST_CELL(Battle_UpdateAttackCommand), GUEST_CELL(Battle_UpdateAbilityCommand),
    GUEST_CELL(Battle_UpdateItemCommand),   GUEST_CELL(Battle_UpdateExamineCommand),
    GUEST_CELL(Battle_StartDefend),         GUEST_CELL(Battle_ArmCommands),
    GUEST_CELL(Battle_RunEscapeCommand),    GUEST_CELL(Battle_UpdateGeneStep),
};

/* 0x801EAC04 */
/* D_801EAC04 */
GuestCallback g_BattleTurnSetupStepHandlers[3] = {
    GUEST_CELL(Battle_TurnSetupBegin),
    GUEST_CELL(Battle_TurnSetupEnemyMessages),
    GUEST_CELL(Battle_TurnSetupWait),
};

/* 0x801EAC10 */
/* D_801EAC10 */
GuestCallback g_BattleTurnsStepHandlers[5] = {
    GUEST_CELL(Battle_RunTurnNext),  GUEST_CELL(Battle_RunTurnAction), GUEST_CELL(Battle_RunTurnEffect),
    GUEST_CELL(Battle_RunTurnLearn), GUEST_CELL(Battle_TurnEnd),
};

/* 0x801EAC24 */
/* D_801EAC24 */
GuestCallback g_BattleTurnNextSubStepHandlers[2] = {
    GUEST_CELL(Battle_TurnNextPick),
    GUEST_CELL(Battle_TurnNextStart),
};

/* 0x801EAC2C */
/* D_801EAC2C */
GuestCallback g_BattleTurnActionSubStepHandlers[6] = {
    GUEST_CELL(Battle_TurnActionPass),       GUEST_CELL(Battle_TurnActionAttack),
    GUEST_CELL(Battle_TurnActionPass),       GUEST_CELL(Battle_RunTurnActionEscape),
    GUEST_CELL(Battle_RunTurnActionAbility), GUEST_CELL(Battle_RunTurnActionItem),
};

/* 0x801EAC44 */
/* D_801EAC44 */
GuestCallback g_BattleTurnEscapeStepHandlers[2] = {
    GUEST_CELL(Battle_TurnEscapeStart),
    GUEST_CELL(Battle_TurnEscapeWait),
};

/* 0x801EAC4C */
/* D_801EAC4C */
GuestCallback g_BattleTurnAbilityStepHandlers[3] = {
    GUEST_CELL(Battle_SelectAbility),
    GUEST_CELL(Battle_TurnAbilityLoad),
    GUEST_CELL(Battle_TurnAbilityStart),
};

/* 0x801EAC58: the abilities `Recall` (ability 36 in GAME.EMI) casts at random.
 * Battle_PickTarget (0x801D3844) picks a slot with RANDOM_MASK(0x1F) and makes that
 * ability the action's ability. 32 slots, one ability ID each; the repeated
 * Burn entry weights the pick. */
/* D_801EAC58 */
volatile u8 g_BattleRecallAbilities[32] = {
    0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76,
    0x5B, 0x5B, 0x5E, 0x5E, 0x64, 0x61, 0x67, 0x5C, 0x5F, 0x65, 0x62, 0x46, 0x4B, 0x52, 0x54, 0x55,
};

/* 0x801EAC78: the abilities `MagicShuffle` (37) and `Trump` (140) cast at
 * random. Battle_PickTarget (0x801D3844) picks a slot with RANDOM_MASK(0x1F) and
 * makes that ability the action's ability. 32 slots, one ability ID each; the
 * repeated Burn entry weights the pick. */
/* D_801EAC78 */
volatile u8 g_BattleMagicShuffleAbilities[32] = {
    0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x76, 0x5B, 0x5B, 0x5E, 0x5E, 0x64, 0x61, 0x67, 0x5C,
    0x5F, 0x65, 0x62, 0x66, 0x6A, 0x5D, 0x60, 0x46, 0x47, 0x4B, 0x52, 0x54, 0x55, 0x6B, 0x6C, 0x37,
};

/* 0x801EAC98 */
/* D_801EAC98 */
GuestCallback g_BattleTurnItemStepHandlers[3] = {
    GUEST_CELL(Battle_TurnItemName),
    GUEST_CELL(Battle_TurnItemLoad),
    GUEST_CELL(Battle_TurnItemStart),
};

/* 0x801EACA4 */
/* D_801EACA4 */
GuestCallback g_BattleTurnEffectSubStepHandlers[3] = {
    GUEST_CELL(Battle_TurnEffectPlay),
    GUEST_CELL(Battle_TurnEffectKeyOff),
    GUEST_CELL(Battle_EndEffectLoad),
};

/* 0x801EACB0 */
/* D_801EACB0 */
GuestCallback g_BattleTurnLearnSubStepHandlers[3] = {
    GUEST_CELL(Battle_TurnLearnTest),
    GUEST_CELL(Battle_TurnLearnMessage),
    GUEST_CELL(Battle_TurnEnemyMessages),
};

/* 0x801EACBC */
/* D_801EACBC */
GuestCallback g_BattleRoundEndStepHandlers[3] = {
    GUEST_CELL(Battle_RunRoundEndBegin),
    GUEST_CELL(Battle_RoundEndStatuses),
    GUEST_CELL(Battle_WaitVoiceSlots),
};

/* 0x801EACC8 */
/* D_801EACC8 */
GuestCallback g_BattleRoundEndBeginSubStepHandlers[3] = {
    GUEST_CELL(Battle_RoundEndStartRound),
    GUEST_CELL(Battle_RoundEndAdvance),
    GUEST_CELL(Battle_WaitVoiceSlots),
};

/* 0x801EACD4 */
/* D_801EACD4 */
GuestCallback g_BattleResultStepHandlers[5] = {
    GUEST_CELL(Battle_RunResultFormEnd), GUEST_CELL(Battle_RunResultVictory),   GUEST_CELL(Battle_RunResultDefeat),
    GUEST_CELL(Battle_RunResultReload),  GUEST_CELL(Battle_RunResultWriteBack),
};

/* 0x801EACE8 */
/* D_801EACE8 */
GuestCallback g_BattleResultFormEndSubStepHandlers[3] = {
    GUEST_CELL(Battle_ResultFormEndBegin),
    GUEST_CELL(Battle_ResultFormEndSpawn),
    GUEST_CELL(Battle_LoadEndOverlay),
};

/* 0x801EACF4 */
/* D_801EACF4 */
GuestCallback g_BattleResultVictorySubStepHandlers[3] = {
    GUEST_CELL(Battle_ResultVictoryStart),
    GUEST_CELL(Battle_ResultVictoryWait),
    GUEST_CELL(func_801EEC58),
};

/* 0x801EAD00 */
/* D_801EAD00 */
GuestCallback g_BattleResultDefeatSubStepHandlers[3] = {
    GUEST_CELL(Battle_ResultDefeatStart),
    GUEST_CELL(Battle_ResultDefeatWait),
    GUEST_CELL(func_801EEC04),
};

/* 0x801EAD0C */
/* D_801EAD0C */
GuestCallback g_BattleResultReloadSubStepHandlers[5] = {
    GUEST_CELL(Battle_ResultFormEndBegin), GUEST_CELL(Battle_ResultFormEndSpawn), GUEST_CELL(Battle_ReloadPartySprites),
    GUEST_CELL(Battle_ReloadAreaAudio),    GUEST_CELL(Battle_WaitAreaReload),
};

/* 0x801EAD20 */
/* D_801EAD20 */
GuestCallback g_BattleResultWriteBackSubStepHandlers[4] = {
    GUEST_CELL(Battle_ReloadFieldText),
    GUEST_CELL(Battle_ReloadMusicBank),
    GUEST_CELL(Battle_WriteBackParty),
    GUEST_CELL(Battle_ResultWaitWindow),
};

/* 0x801EAD30 */
/* clang-format off */
/* D_801EAD30 */
BattleFrameBevel g_BattleFrameBevels[BATTLE_BEVEL_COUNT / 2][2] = {
    {{{2, 0}, {103, 0}, {0, 2}, {105, 2}}, {{1, 0}, {104, 0}, {3, 2}, {102, 2}}},
    {{{2, 0}, {74, 0}, {0, 2}, {76, 2}}, {{1, 0}, {75, 0}, {3, 2}, {73, 2}}},
    {{{2, 0}, {70, 0}, {0, 2}, {72, 2}}, {{1, 0}, {71, 0}, {3, 2}, {69, 2}}},
    {{{2, 0}, {102, 0}, {0, 2}, {104, 2}}, {{1, 0}, {103, 0}, {3, 2}, {101, 2}}},
    {{{2, 0}, {278, 0}, {0, 2}, {280, 2}}, {{1, 0}, {279, 0}, {3, 2}, {277, 2}}},
    {{{2, 0}, {38, 0}, {0, 2}, {40, 2}}, {{1, 0}, {39, 0}, {3, 2}, {37, 2}}},
    {{{2, 0}, {94, 0}, {0, 2}, {96, 2}}, {{1, 0}, {95, 0}, {3, 2}, {93, 2}}},
    {{{2, 0}, {188, 0}, {0, 2}, {190, 2}}, {{1, 0}, {189, 0}, {3, 2}, {187, 2}}},
    {{{2, 0}, {282, 0}, {0, 2}, {284, 2}}, {{1, 0}, {283, 0}, {3, 2}, {281, 2}}},
};
/* clang-format on */

/* 0x801EAE50 */
u16 D_801EAE50[34] = {
    0x0069, 0x000C, 0x0014, 0x0006, 0x0069, 0x000E, 0x0118, 0x000F, 0x0118, 0x00B4, 0x0028, 0x000F,
    0x0048, 0x000F, 0x0000, 0x0000, 0x004C, 0x0011, 0x0038, 0x0006, 0x0068, 0x000F, 0x0141, 0x00F1,
    0x0069, 0x0003, 0x0015, 0x0006, 0x0060, 0x0016, 0x00BE, 0x0016, 0x011C, 0x0016,
};

/* 0x801EAE94 */
/* D_801EAE94 */
u8 s_BattlePanelOffsets[14][2] = {
    {0x10, 0x10},
    {0x10, 0x00},
    {0x10, 0x20},
    {0x00, 0x10},
    {0x20, 0x10},
    {0x00, 0x00},
    {0x20, 0x00},
    {0x00, 0x00},
    {0x15, 0x12},
    {0xA0, 0x3A},
    {0x5D, 0x00},
    {0xBB, 0x00},
    {0x19, 0x01},
    {0x00, 0x00},
};

/* 0x801EAEB0 */
volatile u32 D_801EAEB0[14] = {
    0x006B7441, 0x00000000, 0x006C6241, 0x00000000, 0x00657355, 0x00000000, 0x00617845,
    0x00000000, 0x00666544, 0x00000000, 0x00676843, 0x00000000, 0x00637345, 0x00000000,
};

/* 0x801EAEE8 */
BattlePanelFrame D_801EAEE8[7] = {
    {108, 122, {0x97, 0x00, 0x76, 0x00}},
    {140, 62,  {0x9F, 0x00, 0x54, 0x00}},
    {140, 142, {0x9F, 0x00, 0x8B, 0x00}},
    {88,  101, {0x85, 0x00, 0x6F, 0x00}},
    {191, 101, {0xBA, 0x00, 0x6F, 0x00}},
    {88,  70,  {0x82, 0x00, 0x52, 0x00}},
    {191, 70,  {0xBC, 0x00, 0x52, 0x00}},
};

/* 0x801EAF20 */
static u8 s_gap_801EAF20[12] = {
    0x0B, 0x03, 0x09, 0x00, 0x06, 0x01, 0x05, 0x00, 0x70, 0x41, 0x12, 0x00,
};

/* 0x801EAF2C */
volatile u8 D_801EAF2C[16] = {
    0x34, 0xF4, 0x04, 0x04, 0x37, 0xF4, 0xFC, 0x04, 0x34, 0xF7, 0x04, 0xFC, 0x37, 0xF7, 0xFC, 0xFC,
};

/* 0x801EAF3C */
/* D_801EAF3C */
u16 g_BattleTurnPriorityMultipliers[6] = {
    0x0064, 0x007D, 0x0096, 0x00C8, 0x00FA, 0x0000,
};

/* 0x801EAF48 */
volatile s8 D_801EAF48[4][16] = {
    {4,  2, 2, 2, 0, 0, 0, 0, 0, 0, -1, -1, -1, -2, -2, -4 },
    {6,  3, 3, 3, 0, 0, 0, 0, 0, 0, -2, -2, -2, -3, -3, -6 },
    {8,  4, 4, 4, 0, 0, 0, 0, 0, 0, -3, -3, -3, -4, -4, -8 },
    {10, 5, 5, 5, 0, 0, 0, 0, 0, 0, -4, -4, -4, -5, -5, -10},
};

/* 0x801EAF88 */
/* D_801EAF88 */
volatile u8 g_BattleLevelThresholds[12] = {
    0x10, 0x24, 0x40, 0x63, 0x63, 0x63, 0x08, 0x10, 0x20, 0x30, 0x63, 0x63,
};

/* 0x801EAF94 */
/* D_801EAF94 */
u8 s_BattleDamageBandDivisors[12] = {
    0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x12, 0x14, 0x00, 0x00, 0x00,
};

/* 0x801EAFA0 */
s32 D_801EAFA0[8] = {
    218, 230, 243, 256, 269, 282, 294, 307,
};

/* 0x801EAFC0 */
s16 D_801EAFC0[8] = {
    300, 200, 200, 150, 125, 100, 50, 0,
};

/* 0x801EAFD0 */
u16 D_801EAFD0[18] = {
    0x0300, 0x0400, 0x0500, 0x0301, 0x0401, 0x0501, 0x0302, 0x0402, 0x0502,
    0x0303, 0x0403, 0x0503, 0x0304, 0x0404, 0x0504, 0x0305, 0x0405, 0x0505,
};

/* 0x801EAFF4 */
/* D_801EAFF4 */
u8 s_BattleStatusRecoveryPenalties[8] = {
    0xC8, 0x96, 0x64, 0x4B, 0x32, 0x19, 0x00, 0x00,
};

/* 0x801EAFFC */
/* D_801EAFFC */
u8 s_BattleStatusRecoveryChances[4] = {
    0x19,
    0x32,
    0x4B,
    0x00,
};

/* 0x801EB000 */
/* D_801EB000 */
u8 s_BattleActionNames[12][13] = {
    "Attack",
    T_SP T_NUM "\x1B" T_NUM "\x1C",
    "Examine",
    T_SP T_NUM "\x1F" T_NUM "\x20",
    "Defend",
    "Charge",
    "Reprisal",
    "Critical",
    "Lucky" T_SP "Strike",
    "Instant" T_SP "Kill",
    "Escape",
    "Counter",
};

/* 0x801EB09C */
volatile u16 D_801EB09C[1][10] = {
    {0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E, 0x001F, 0x0020, 0x0021, 0x0022},
};

/* 0x801EB0B0 */
/* D_801EB0B0 */
Offset2S8 g_BattlePanelOffsets[COMBATANT_COUNT][4] = {
    {{4, -16},  {-4, -16}, {-4, -16}, {4, -16} },
    {{0, -16},  {0, -16},  {0, -12},  {0, -12} },
    {{0, -25},  {0, -25},  {0, -25},  {0, -25} },
    {{0, -16},  {0, -16},  {4, -16},  {-4, -16}},
    {{0, -30},  {0, -30},  {0, -30},  {0, -30} },
    {{4, -16},  {-4, -16}, {4, -16},  {-4, -16}},
    {{4, -6},   {0, -6},   {0, -6},   {0, -6}  },
    {{-8, -20}, {8, -20},  {-2, -12}, {2, -12} },
    {{4, -22},  {-4, -22}, {0, -22},  {0, -22} },
    {{4, -16},  {0, -16},  {0, -16},  {0, -16} },
    {{0, -18},  {0, -18},  {0, -18},  {0, -18} },
};

/* 0x801EB108 */
/* D_801EB108 */
u8 s_BattlePanelYOffsets[20] = {
    0x18, 0x18, 0x20, 0x1C, 0x34, 0x34, 0x1C, 0x1C, 0x2E, 0x2E,
    0x26, 0x26, 0x14, 0x14, 0x28, 0x20, 0x28, 0x26, 0x00, 0x00,
};

/* 0x801EB11C */
static u8 s_gap_801EB11C[4] = {0};

/* 0x801EB120 */
/* D_801EB120 */
GuestCallback g_BattlePartyModeHandlers[13] = {
    GUEST_CELL(Battle_PartyModeInit),
    GUEST_CELL(Battle_PartyDoNothing),
    GUEST_CELL(func_801DF3B8),
    GUEST_CELL(Battle_PartyRunIdle),
    GUEST_CELL(Battle_PartyRunCharacterStep),
    GUEST_CELL(Battle_PartyRunTaskStep),
    GUEST_CELL(Battle_PartyRunHit),
    GUEST_CELL(Battle_PartyRunCast),
    GUEST_CELL(Battle_PartyRunAction),
    GUEST_CELL(Battle_PartyDoNothing_801E1B5C),
    GUEST_CELL(Battle_PartyRunMode10),
    GUEST_CELL(func_801E1C78),
    GUEST_CELL(Battle_PartyRunItem),
};

/* D_801EB154 */
GuestCallback g_BattlePartyMode3StepHandlers[2] = {
    GUEST_CELL(Battle_PartyStartTargetFlash),
    GUEST_CELL(Battle_PartyRunTargetFlash),
};

/* 0x801EB15C */
/* D_801EB15C */
GuestCallback g_BattlePartyCharacterStepHandlers[11] = {
    GUEST_CELL(Battle_PartyStartCharacterAnim), GUEST_CELL(Battle_PartyStartCharacterAnim),
    GUEST_CELL(Battle_PartyStartCharacterAnim), GUEST_CELL(Battle_PartyStartCharacterAnim),
    GUEST_CELL(Battle_PartyStartCharacterAnim), GUEST_CELL(Battle_PartyStartCharacterAnim),
    GUEST_CELL(Battle_PartyStartCharacterAnim), GUEST_CELL(Battle_PartyStartCharacterAnim),
    GUEST_CELL(Battle_PartyStartCharacterAnim), GUEST_CELL(Battle_PartyStartCharacterAnim),
    GUEST_CELL(Battle_PartyStartCharacterAnim),
};

/* 0x801EB188 */
/* D_801EB188 */
GuestCallback g_BattlePartyDragonFormCharacterHandlers[1] = {
    GUEST_CELL(Battle_PartyRunDragonFormStep),
};

/* 0x801EB18C */
/* D_801EB18C */
u8 s_BattleCharacterSprites[0x28] = {
    0x0D, 0x26, 0x19, 0x0A, 0x0A, 0x04, 0x23, 0x12, 0x0B, 0x0A, 0x20, 0x00, 0x21, 0x16,
    0x10, 0x13, 0x12, 0x16, 0x21, 0x12, 0x12, 0x21, 0x00, 0x08, 0x10, 0x13, 0x11, 0x0D,
    0x0D, 0x11, 0x11, 0x00, 0x00, 0x0F, 0x0F, 0x0C, 0x0C, 0x00, 0x00, 0x00,
};

/* 0x801EB1B4 */
/* D_801EB1B4 */
GuestCallback g_BattleTaskStepHandlers[2] = {
    GUEST_CELL(Battle_PartyPlayStrikeSEAfterAnim),
    GUEST_CELL(Battle_PartyEndStrike),
};

/* 0x801EB1BC */
/* D_801EB1BC */
GuestCallback g_BattlePartyHitStepHandlers[6] = {
    GUEST_CELL(func_801DFC20),         GUEST_CELL(Battle_PartyRunDamage),   GUEST_CELL(func_801DFC20),
    GUEST_CELL(Battle_PartyRunRecoil), GUEST_CELL(Battle_PartyRunKnockout), GUEST_CELL(Battle_PartyRunHPChange),
};

/* 0x801EB1D4 */
/* D_801EB1D4 */
GuestCallback g_BattlePartyDamageStepHandlers[3] = {
    GUEST_CELL(Battle_PartyDamageStart),
    GUEST_CELL(Battle_PartyWaitHitAnim),
    GUEST_CELL(Battle_PartyDamageEnd),
};

/* 0x801EB1E0 */
/* D_801EB1E0 */
GuestCallback g_BattlePartyRecoilStepHandlers[5] = {
    GUEST_CELL(Battle_PartyRecoilStart),    GUEST_CELL(Battle_PartyRecoilSlide), GUEST_CELL(Battle_PartyRecoilApply),
    GUEST_CELL(Battle_PartyRecoilWaitAnim), GUEST_CELL(Battle_PartyDamageEnd),
};

/* 0x801EB1F4 */
/* D_801EB1F4 */
GuestCallback g_BattlePartyKnockoutStepHandlers[7] = {
    GUEST_CELL(Battle_PartyKnockoutStart),     GUEST_CELL(Battle_PartySurviveWithOneHP),
    GUEST_CELL(Battle_PartyEnterMode3),        GUEST_CELL(Battle_PartyKnockoutBreakGear),
    GUEST_CELL(Battle_PartyRunKnockoutPhase),  GUEST_CELL(Battle_PartyKnockoutBreakGear),
    GUEST_CELL(Battle_PartyKnockoutBreakGear),
};

/* 0x801EB210 */
/* D_801EB210 */
GuestCallback g_BattlePartyKnockoutPhaseHandlers[2] = {
    GUEST_CELL(Battle_PartyKnockoutFormEnd),
    GUEST_CELL(Battle_PartyKnockoutRelease),
};

/* 0x801EB218 */
/* D_801EB218 */
GuestCallback g_BattlePartyHPChangeStepHandlers[3] = {
    GUEST_CELL(Battle_PartyApplyHPChange),
    GUEST_CELL(Battle_PartyWaitHitAnim),
    GUEST_CELL(Battle_PartyEndHPChange),
};

/* 0x801EB224 */
/* D_801EB224 */
GuestCallback g_BattlePartyCastStepHandlers[3] = {
    GUEST_CELL(Battle_PartyStartCast),
    GUEST_CELL(Battle_PartyPlayCastSE),
    GUEST_CELL(Battle_PartyAdvanceMode),
};

/* 0x801EB230 */
/* D_801EB230 */
u8 g_BattleCharacterStepIds[0x28] = {
    0x09, 0x19, 0x11, 0x0B, 0x18, 0x01, 0x30, 0x03, 0x25, 0x00, 0x21, 0x00, 0x21, 0x16,
    0x14, 0x1F, 0x03, 0x16, 0x21, 0x03, 0x03, 0x21, 0x00, 0x16, 0x14, 0x1F, 0x0D, 0x17,
    0x17, 0x11, 0x11, 0x00, 0x00, 0x30, 0x30, 0x12, 0x12, 0x00, 0x00, 0x00,
};

/* 0x801EB258 */
/* D_801EB258 */
GuestCallback g_BattlePartyActionStepHandlers[5] = {
    GUEST_CELL(Battle_PartyWaitAnimNextStep),   GUEST_CELL(Battle_PartyPayCommandAP),
    GUEST_CELL(Battle_PartyDoNothing_801E1ADC), GUEST_CELL(Battle_PartyStepAnim),
    GUEST_CELL(Battle_PartySetBlocked),
};

/* 0x801EB26C */
/* D_801EB26C */
GuestCallback g_BattlePartyMode10StepHandlers[2] = {
    GUEST_CELL(func_801E1BA8),
    GUEST_CELL(Battle_PartyEnterMode2),
};

/* 0x801EB274 */
/* D_801EB274 */
GuestCallback g_BattlePartyItemStepHandlers[2] = {
    GUEST_CELL(Battle_PartyStartItemAnim),
    GUEST_CELL(Battle_PartyEnterAction),
};

/* 0x801EB27C */
/* D_801EB27C */
GuestCallback g_BattlePartyDragonFormStepHandlers[3] = {
    GUEST_CELL(Battle_PartyStartFormEffect),
    GUEST_CELL(Battle_PartyPlayStrikeSE),
    GUEST_CELL(Battle_PartyEndFormEffect),
};

/* 0x801EB288 */
u8 g_BattleDesertScript[12] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01, 0x00, 0x00,
};

/* 0x801EB294 */
/* D_801EB294 */
GuestCallback g_BattleUpdateEnemiesHandlers[1] = {
    GUEST_CELL(Battle_DispatchEnemyMode),
};

/* 0x801EB298 */
GuestCallback D_801EB298[63] = {
    0,
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1AA8),
    GUEST_CELL(func_800C1860),
    GUEST_CELL(func_800C1820),
    GUEST_CELL(func_800C190C),
    GUEST_CELL(func_800C1820),
    GUEST_CELL(func_800C1B40),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1CD8),
    GUEST_CELL(func_800C1DC4),
    GUEST_CELL(func_800C1EB0),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C181C),
    GUEST_CELL(func_800C1A34),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1CC4),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C19B4),
    GUEST_CELL(func_800C19BC),
    GUEST_CELL(func_800C184C),
    GUEST_CELL(func_800C19E8),
    GUEST_CELL(func_800C1B84),
    GUEST_CELL(func_800C181C),
    GUEST_CELL(func_800C19E4),
    GUEST_CELL(func_800C1CD8),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1850),
    GUEST_CELL(func_800C1B6C),
    GUEST_CELL(func_800C1D88),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C18F0),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C181C),
    GUEST_CELL(func_800C181C),
    GUEST_CELL(func_800C1950),
    GUEST_CELL(func_800C1810),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1C58),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1DB0),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C1C98),
    GUEST_CELL(func_800C193C),
    GUEST_CELL(func_800C1804),
    GUEST_CELL(func_800C18F0),
    GUEST_CELL(func_800C1A54),
    GUEST_CELL(func_800C18F0),
    GUEST_CELL(func_800C18FC),
    GUEST_CELL(func_800C1810),
    GUEST_CELL(func_800C1814),
    GUEST_CELL(func_800C1810),
    GUEST_CELL(func_800C18FC),
    GUEST_CELL(func_800C1838),
    GUEST_CELL(func_800C1864),
};

/* 0x801EB394 */
/* D_801EB394 */
u8 s_BattlePartialPartyTargetWeights[3][2] = {
    {0x09, 0x07},
    {0x0C, 0x04},
    {0x08, 0x08},
};

/* 0x801EB39C */
/* D_801EB39C */
u8 s_BattleFullPartyTargetWeights[6][3] = {
    {0x06, 0x06, 0x04},
    {0x0A, 0x03, 0x03},
    {0x06, 0x05, 0x05},
    {0x08, 0x05, 0x03},
    {0x06, 0x06, 0x04},
    {0x08, 0x05, 0x03},
};

/* 0x801EB3B0 */
/* D_801EB3B0 */
GuestCallback g_BattleEnemyModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    GUEST_CELL(Battle_EnemyModeInit),        GUEST_CELL(Battle_EnemyRunEntrance),
    GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
    GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
    GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
    GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288),
};

/* 0x801EB3E0 */
static u8 s_gap_801EB3E0[4] = {0};

/* 0x801EB3E4 */
/* D_801EB3E4 */
GuestCallback g_BattleEnemyEntranceStepHandlers[2] = {
    GUEST_CELL(Battle_EnemyRunAppear),
    GUEST_CELL(Battle_EnemyRunEntryStep),
};

/* 0x801EB3EC */
/* D_801EB3EC */
GuestCallback g_BattleEnemyAppearStepHandlers[2] = {
    GUEST_CELL(Battle_EnemyStartAppear),
    GUEST_CELL(Battle_EnemyGrowIn),
};

/* 0x801EB3F4 */
/* D_801EB3F4 */
GuestCallback g_BattleEnemyEntryMoveStepHandlers[2] = {
    GUEST_CELL(Battle_EnemyStartEntryMove),
    GUEST_CELL(Battle_EnemyRunEntryMove),
};

/* 0x801EB3FC */
/* D_801EB3FC */
GuestCallback g_BattleEnemyMode3StepHandlers[2] = {
    GUEST_CELL(Battle_EnemyStartTargetFlash),
    GUEST_CELL(Battle_EnemyRunTargetFlash),
};

/* 0x801EB404 */
/* D_801EB404 */
GuestCallback g_BattleEnemyStrikeStepHandlers[2] = {
    GUEST_CELL(Battle_EnemyPlayStrikeSEAfterAnim),
    GUEST_CELL(Battle_EnemyEndStrike),
};

/* 0x801EB40C */
/* D_801EB40C */
GuestCallback g_BattleEnemyHitStepHandlers[6] = {
    GUEST_CELL(Battle_EnemyEnterStep1),   GUEST_CELL(Battle_EnemyUpdateDamage), GUEST_CELL(Battle_EnemyEnterStep1),
    GUEST_CELL(Battle_EnemyUpdateRecoil), GUEST_CELL(Battle_EnemyRunDefeat),    GUEST_CELL(Battle_EnemyRunHPChange),
};

/* 0x801EB424 */
/* D_801EB424 */
GuestCallback g_BattleEnemyDamageStepHandlers[3] = {
    GUEST_CELL(Battle_EnemyDamageStart),
    GUEST_CELL(Battle_EnemyNextSubStepAfterAnim),
    GUEST_CELL(Battle_EnemyDamageEnd),
};

/* 0x801EB430 */
/* D_801EB430 */
GuestCallback g_BattleEnemyRecoilStepHandlers[5] = {
    GUEST_CELL(Battle_EnemyRecoilStart),    GUEST_CELL(Battle_EnemyRecoilSlide), GUEST_CELL(Battle_EnemyRecoilApply),
    GUEST_CELL(Battle_EnemyRecoilWaitAnim), GUEST_CELL(Battle_EnemyDamageEnd),
};

/* 0x801EB444 */
/* D_801EB444 */
GuestCallback g_BattleEnemyDefeatStepHandlers[4] = {
    GUEST_CELL(Battle_EnemyStartDefeatEffect),
    GUEST_CELL(Battle_EnemyGrowDefeat),
    GUEST_CELL(Battle_EnemyFlashDefeat),
    GUEST_CELL(Battle_EnemyShrinkDefeat),
};

/* 0x801EB454 */
/* D_801EB454 */
GuestCallback g_BattleEnemyHPChangeStepHandlers[3] = {
    GUEST_CELL(Battle_EnemyApplyHPChange),
    GUEST_CELL(Battle_EnemyNextSubStepAfterAnim),
    GUEST_CELL(Battle_EnemyEndHPChange),
};

/* 0x801EB460 */
/* D_801EB460 */
GuestCallback g_BattleEnemyCastStepHandlers[3] = {
    GUEST_CELL(Battle_EnemyStartCast),
    GUEST_CELL(Battle_EnemyPlayCastSE),
    GUEST_CELL(Battle_EnemyAdvanceMode),
};

/* 0x801EB46C */
/* D_801EB46C */
GuestCallback g_BattleEnemyActionStepHandlers[3] = {
    GUEST_CELL(Battle_EnemyWaitAnimNextStep),
    GUEST_CELL(Battle_EnemyPayCommandAP),
    GUEST_CELL(func_801E4ECC),
};

/* 0x801EB478 */
/* D_801EB478 */
GuestCallback g_BattleEnemyEscapeStepHandlers[3] = {
    GUEST_CELL(Battle_EnemyStartEscape),
    GUEST_CELL(func_801E50C0),
    GUEST_CELL(Battle_EnemyEndEscape),
};

/* 0x801EB484 */
static u8 s_gap_801EB484[16] = {
    0x00, 0x00, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* 0x801EB494 */
/* D_801EB494 */
u8 s_BattleBattlerStepIds[48] = {
    0xFF, 0xFF, 0xFF, 0x05, 0x04, 0xFF, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x01, 0x01, 0x02, 0x03, 0x04, 0x05, 0x05, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01,
    0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x07, 0x08, 0x08, 0x70, 0x41, 0x12, 0x00,
};

/* 0x801EB4C4 */
static u8 s_gap_801EB4C4[0x14] = {0};

/* 0x801EB4D8 */
/* D_801EB4D8 */
BattleTurn* g_BattleActorTurn = 0;

/* 0x801EB4DC */
BattleEventSlot* D_801EB4DC = 0;

/* 0x801EB4E0 */
/* D_801EB4E0 */
PartyMember* g_BattleEffectBattler = 0;

/* 0x801EB4E4 */
static u8     s_gap_801EB4E4[4]    = {0};
/* D_801EB4E8 */
EnemyBattler* g_BattleCurrentEnemy = 0;
static u8     s_gap_801EB4EC[4]    = {0};

/* D_801EB4F0 */
BattleEventSlot g_BattleEventSlots[8] = {0};

/* 0x801EB550 */
BattleRank D_801EB550[22] = {0};

/* 0x801EB5A8 */
u8 D_801EB5A8 = 0;

/* 0x801EB5AC */
static u8 s_gap_801EB5AC[4] = {0};

/* D_801EB5B0 */
BattleMessageSlot g_BattleMessages[16] = {0};

/* 0x801EB630 */
/* D_801EB630 */
EnemyBattler g_BattleEnemyBattlers[8] = {0};

/* 0x801EBEF0 */
static u8 s_gap_801EBEF0[0x14] = {0};

/* 0x801EBF04 */
u8 D_801EBF04 = 0;

/* 0x801EBF08 */
/* D_801EBF08 */
u8* g_BattleMessageSlot = 0;

/* 0x801EBF0C */
static u8 s_gap_801EBF0C[0x14] = {0};

/* 0x801EBF20 */
/* D_801EBF20 */
/* The party battler rows Battle_StartFormRestore copies into g_Game.members; Battle_IsDragonFormQueued and Battle_ResultFormEndSpawn read
 * their header.flags and turn.action_flags. */
/* D_801EBF20 */
PartyMember s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT] = {0};

/* 0x801EC2E0 */
BattleEffect* volatile D_801EC2E0 = NULL;
u8        D_801EC2E4              = 0;
/* D_801EC2E8 */
Stats     g_BattleCalcStats[2]    = {0};
u8        D_801EC328              = 0;
static u8 s_gap_801EC32C[4]       = {0};

/* 0x801EC330 */
/* D_801EC330 */
BattleEffect g_BattleEffects[48] = {0};

/* 0x801ED9B0 */
PanelOwner D_801ED9B0[8] = {0};
