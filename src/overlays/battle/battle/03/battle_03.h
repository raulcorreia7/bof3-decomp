#ifndef OVERLAY_BATTLE_BATTLE_03_H
#define OVERLAY_BATTLE_BATTLE_03_H

/* The battle/battle/03 overlay's local declarations: the command, step and damage dispatch tables, its actor views and the prototypes its units share. The common records are in battle/records. */

#include "overlays/battle/battle.h"
#include <stdio.h>
#include <memory.h>
#include "menu/draw.h"
#include <strings.h>

/* retail addresses */

/* Battle state machine: the battle mode byte 0x801462E0 selects one of the six
 * handler words at 0x801D0C04, the step byte 0x801462E1 selects one
 * of the mode's step words, and the sub-step byte 0x801462E2 one of the four
 * entrance words at 0x801D0C1C. */
/* The per-frame passes func_801D1014 runs, in its order. */
/* The damage chain. */
/* The queued battle panel slots, and the size a drawn panel gets: its panel
 * width g_Battle.panel_widths plus this margin, or this margin alone for an empty panel. */
#define BATTLE_PANEL_SLOT_COUNT  5
#define BATTLE_PANEL_SIZE        0x10
/* Current enemy-work pointer cell (fixed RAM, not scratchpad). */
#define BATTLE_CURRENT_ENEMY_PTR (*(volatile EnemyBattler**)&g_BattleCurrentEnemy)
/* Panel-task root pointer cell at 0x801485C8 (u8* volatile). */
#define BATTLE_PANEL_ROOT_BASE   D_80150000
/* Base-pointer accessors for fixed RAM regions (preserve lui+offset codegen).
 */
/* FAKE: retail reads D_80140000 as volatile u16[]. */
#define BATTLE_GLOBAL_RAM_U16    ((volatile u16*)D_80140000)
/* Additional fixed-base tables and dispatch helpers. */
#define BATTLE_ENDING_BYTES      ((volatile u8*)&g_Battle.phase)
/* Single fixed-address globals (inline; no symbol binding required). */
#define BATTLE_GLOBAL_WORD_598C  (*(u32*)&g_GfxPrimCursor)
/* D_80033A08 as a fixed address: retail indexes the window colour words as a literal (addu at,index,at). */
#define BATTLE_GLOBAL_BYTES_3A08 MEM_PTR(u8, 0x80033A08u)
/* The same window color words read a halfword at a time: 32 per window style. */
#define BATTLE_WINDOW_COLORS     ((u16*)BATTLE_GLOBAL_BYTES_3A08)
/* Party slot the entrance pass is on, and the entrance sub-step byte 0x801462E2. */
#define BATTLE_PARTY_CURSOR      (((u8*)&D_80140000)[0x62E5])
#define BATTLE_ENTRANCE_STEP     (((u8*)&D_80140000)[0x62E2])

/* The fixed panel-task argument table preserves the caller's whole argument
 * block for the selected entry; no lifted caller names those seven words yet,
 * so they keep the panel-task spelling and the selector pointer it also
 * receives. No generic entry carries this contract. */
typedef void (*BattlePanelTaskCallback)(s32 panel_arg0, s32 panel_arg1, s32 panel_arg2, s32 panel_arg3, s32 panel_arg4, s32 panel_arg5, s32 panel_arg6, u8* selector);

/* The panel task's type byte (+0x02) selects one of these eight update
 * handlers; Battle_UpdatePanel copies the table and dispatches. */
typedef struct {
    Callback modes[8];
} BattlePanelModeHandlers;

/* The queued slot's effect_type (+0x05) selects one of these eight handlers in slot
 * mode 3 (`g_BattleEffectModeHandlers` row 3); Battle_RunBossEffect copies the
 * table and dispatches. */
typedef struct {
    Callback steps[8];
} BattleBossEffectStepHandlers;

/* The queued slot's effect_type (+0x05) selects one of these 110 handlers in slot
 * mode 1 (`g_BattleEffectModeHandlers` row 1); Battle_RunMagicEffect copies the
 * table and dispatches. */
typedef struct {
    Callback steps[110];
} BattleMagicEffectStepHandlers;

/* The eight random damage percentages Battle_CalcDamage copies to the stack. */
typedef struct DamageSpread {
    u8 percent[8];
} DamageSpread;

ASSERT_SIZE(DamageSpread, 0x8);

/* The battle sub-step byte 0x801462E2 selects one of these four entrance
 * handlers, copied to the stack from 0x801D0C1C. */
typedef struct {
    Callback steps[4];
} BattleEntranceStepHandlers;

/* The queued slot's mode (+0x06, stored by Battle_AllocEffect) selects one
 * of these four effect handlers, copied to the stack from 0x801D0CC0. */
typedef struct {
    Callback modes[4];
} BattleEffectModeHandlers;

/* Drop chance per EnemyDrop.rate, out of 256: 0, 0, 1, 3, 7, 31, 127, 255. */
typedef struct DropChances {
    u8 chance[8];
} DropChances;

ASSERT_SIZE(DropChances, 0x8);

/* The two bevels of each window frame Battle_DrawFrameBevel draws, top then bottom. The frame's window tile is two
 * pixels wider than its bevel (D_801EAE50). */
typedef enum BattleBevel {
    BATTLE_BEVEL_0_TOP = 0, /* no caller in the image; window tiles 0 and 2 are 105 wide */
    BATTLE_BEVEL_0_BOTTOM,
    BATTLE_BEVEL_ENEMY_TOP, /* the enemy panel and the enemy name panel, window tile 8 */
    BATTLE_BEVEL_ENEMY_BOTTOM,
    BATTLE_BEVEL_SMALL_TOP, /* Battle_DrawSmallPanelFrame, window tile 6 */
    BATTLE_BEVEL_SMALL_BOTTOM,
    BATTLE_BEVEL_EVENT_TOP, /* Battle_DrawEventPanelFrame, window tile 10 */
    BATTLE_BEVEL_EVENT_BOTTOM,
    BATTLE_BEVEL_MESSAGE_TOP, /* Battle_DrawMessagePanelFrame, window tile 3 */
    BATTLE_BEVEL_MESSAGE_BOTTOM,
    BATTLE_BEVEL_LABEL_TOP, /* the panels of D_801EAEE8, window tile 5 */
    BATTLE_BEVEL_LABEL_BOTTOM,
    BATTLE_BEVEL_PARTY_1_TOP, /* the party panel for one member, window tile 14; each member adds a frame */
    BATTLE_BEVEL_PARTY_1_BOTTOM,
    BATTLE_BEVEL_PARTY_2_TOP,
    BATTLE_BEVEL_PARTY_2_BOTTOM,
    BATTLE_BEVEL_PARTY_3_TOP,
    BATTLE_BEVEL_PARTY_3_BOTTOM,
    BATTLE_BEVEL_COUNT,
} BattleBevel;

/* One edge of a frame (Battle_DrawFrameBevel): the four vertices of its quad as offsets from the panel origin, in
 * the order setXY4 takes them. */
typedef struct BattleFrameBevel {
    Pos2 top_left;
    Pos2 top_right;
    Pos2 bottom_left;
    Pos2 bottom_right;
} BattleFrameBevel;

ASSERT_SIZE(BattleFrameBevel, 0x10);

/* The battle panel entries; BattlePanel is in battle/records.h. */
/* The battle mode byte 0x801462E0 selects one of these six handlers, copied to
 * the stack from 0x801D0C04. */
typedef struct {
    Callback modes[6];
} BattleModeHandlers;

/* Seven-byte palette table copied from the icon CLUT source at 0x801D0C64. */
typedef struct BattleIconPalette {
    u8 bytes[7];
} BattleIconPalette;

ASSERT_SIZE(BattleIconPalette, 0x7);

/* 8-byte panel frame record: origin of the frame drawn for one panel id. */
typedef struct BattlePanelFrame {
    s16 unk_00;
    u16 unk_02;
    u8  pad_04[4];
} BattlePanelFrame;

ASSERT_SIZE(BattlePanelFrame, 0x8);

/* Ranked owner entries at 0x801EB550 (value at +0, battler index at +2). */
typedef struct BattleRank {
    s16 value;
    u16 index;
} BattleRank;

ASSERT_SIZE(BattleRank, 0x4);

/* The queued slot's effect_type (+0x05) selects one of these 19 handlers in slot mode
 * 0 (`g_BattleEffectModeHandlers` row 0); Battle_RunBattlerEffect copies the table
 * and dispatches. */
typedef struct {
    Callback steps[19];
} BattleBattlerEffectStepHandlers;

/* The form change effect's five step handlers, at 0x801D0F6C. */
typedef struct {
    Callback modes[5];
} BattleFormChangeStepHandlers;

/* The panel task forwarder Battle_DispatchPanelTaskStep calls the routine its selector names
 * with the caller's seven words. */
typedef struct {
    BattlePanelTaskCallback steps[3];
} BattlePanelTaskStepHandlers;

/* Overlay data and routines the sources use; names are the retail addresses. */
extern u8              D_1F800002;
extern u16*            D_800B4A64;
extern u16*            D_800B4A68;
extern BattleSelection g_BattleSelections[];
extern volatile u8     D_80145F18[];
extern u8              D_80145F20[];
/* One-field views of the same records: the party records (stride 0x140) and the
 * enemy records (stride 0x118), each anchored at the field the retail symbol
 * names. */
extern u8              D_80145FB2[];
/* FAKE: Battle_RoundEndStartRound and Battle_GetActionLock only match with the flags cell as its own volatile word. */
extern volatile u32    D_80145FB8[][80];
extern u8              D_80145FCC[];
extern u8              D_801462F6[];
extern u16             D_80146388;
/* The active record's 0x118 result cells. */
extern volatile u16    D_801463B0;
extern volatile u8     D_801463BA;
extern u32             D_801463D0;
extern s16             D_801463DA;
/* The units that must reload the cell after every store read it volatile. */
extern volatile u8     D_80146855;
extern volatile u8     D_80146856;
extern BattlePanel     D_80148332[];
/* UI state byte of the 0x8014837A bundle the entrance sequence writes; the
 * battle/battle/15 and etc/shop/00 targets declare their own. */
extern s32             D_80149298;
extern void            D_801492B8;
extern u8* volatile D_80150000[];
/* Non-const view: a const declaration moves the generated bytes of Battle_ReloadMusicBank. */
extern BGMTrack                   g_BGMTracks[BGM_TRACK_COUNT];
extern u8*                        g_ItemCategoryIds[];
extern u8*                        g_ItemCategoryCounts[];
extern BattleModeHandlers         g_BattleModeHandlers;
extern BattleEntranceStepHandlers g_BattleEntrances;
/* g_BattleIconPalette */
extern BattleIconPalette          g_BattleIconPalette;
/* The overlay head keeps these in .data, so their definitions are non-const. */
extern char                       D_801D0C6C[];
extern char                       D_801D0C70[];
extern char                       D_801D0C74[];
extern s8                         D_801D0C78[];
/* g_BattleDamageSpread */
extern DamageSpread               g_BattleDamageSpread;

extern StepHandlers5                   g_BattleEvents;
extern u8                              s_BattleSEIds[];
extern DropChances                     g_BattleDropChances;
extern BattleEffectModeHandlers        g_BattleEffectModeHandlers;
extern BattleBattlerEffectStepHandlers g_BattleBattlerEffectStepHandlers;
extern BattleMagicEffectStepHandlers   g_BattleMagicEffectStepHandlers;
extern BattleBossEffectStepHandlers    g_BattleBossEffectStepHandlers;
extern StepHandlers5                   g_BattleDamageNumberStepHandlers;
extern StepHandlers3                   g_BattleScreenFlashStepHandlers;
extern StepHandlers3                   g_BattleScreenFadeStepHandlers;
extern StepHandlers3                   g_BattleScreenEffectModeStepHandlers;
extern StepHandlers5                   g_BattleAilmentActorStepHandlers;
extern StepHandlers5                   g_BattleAilmentModeStepHandlers;
extern BattleFormChangeStepHandlers    g_BattleFormChangeStepHandlers;
extern BattlePanelModeHandlers         g_BattlePanelModeHandlers;
extern StepHandlers3                   g_BattlePartyPanelStepHandlers;
extern StepHandlers3                   g_BattleMenuRowsPanelStepHandlers;
extern StepHandlers3                   D_801D0FB8;
extern StepHandlers3                   D_801D0FC4;
/* The panel's four state handlers; Battle_UpdateEnemyPanel copies them to the stack
 * before the indexed call. */
extern Callback                        g_BattleEnemyPanelStepHandlers[4];
extern StepHandlers3                   g_BattleMemberPanelStepHandlers;
extern BattlePanelTaskStepHandlers     g_BattlePanelTaskForwarders;
extern StepHandlers3                   g_BattleEventPanelStepHandlers;
extern StepHandlers4                   g_BattleMessagePanelStepHandlers;
extern Callback                        g_BattleCommandStepHandlers[];
extern u16                             D_801EABCC[];
extern Callback                        g_BattleCommandPanelStepHandlers[];
extern Callback                        g_BattleRunCommandStepHandlers[];
extern Callback                        g_BattleTurnSetupStepHandlers[];
extern Callback                        g_BattleTurnsStepHandlers[];
extern Callback                        g_BattleTurnNextStepHandlers[];
extern Callback                        g_BattleTurnActionStepHandlers[];
extern Callback                        g_BattleTurnEscapeStepHandlers[];
extern Callback                        g_BattleTurnAbilityStepHandlers[];
extern volatile u8                     g_BattleRecallAbilities[];
extern volatile u8                     g_BattleMagicShuffleAbilities[];
extern Callback                        g_BattleTurnItemStepHandlers[];
extern Callback                        g_BattleTurnEffectStepHandlers[];
extern Callback                        g_BattleTurnLearnStepHandlers[];
extern Callback                        g_BattleRoundEndStepHandlers[];
extern Callback                        g_BattleRoundEndBeginStepHandlers[];
extern Callback                        g_BattleResultStepHandlers[];
extern Callback                        g_BattleResultFormEndStepHandlers[];
extern Callback                        g_BattleResultVictoryStepHandlers[];
extern Callback                        g_BattleResultDefeatStepHandlers[];
extern Callback                        g_BattleResultReloadStepHandlers[];
extern Callback                        g_BattleResultWriteBackStepHandlers[];
extern BattleFrameBevel                g_BattleFrameBevels[BATTLE_BEVEL_COUNT / 2][2];
extern u16                             D_801EAE50[];
extern u16                             D_801EAE52[];
extern u8                              s_BattlePanelOffsets[][2];
extern s8                              D_801EAEA4[]; /* panel x offsets: [0] for types 0 and 3, [2] otherwise */
extern volatile u32                    D_801EAEB0[]; /* panel icon blit table */
extern BattlePanelFrame                D_801EAEE8[];
extern u8                              D_801EAF27[];
extern volatile u8                     D_801EAF2C[];
extern volatile u8                     D_801EAF2D[];
extern volatile u8                     D_801EAF2E[];
extern volatile u8                     D_801EAF2F[];
extern volatile s8                     D_801EAF48[4][16];              /* the enemy turn-order agility roll per level rank */
extern u8                              s_BattleDamageBandDivisors[12]; /* nine damage divisor bytes, then three pad bytes */
extern s32                             D_801EAFA0[8];                  /* melee damage multipliers */
extern s16                             D_801EAFC0[8];                  /* offensive-holy multipliers */
extern u16                             D_801EAFD0[];                   /* Effect id triplets indexed by the local work's pending-effect halfword. */
extern u8                              s_BattleStatusRecoveryPenalties[];
extern u8                              s_BattleStatusRecoveryChances[];
extern u8                              s_BattleActionNames[12][13];
extern u8                              D_801EB00D[];
extern s32                             D_801EB04E;
extern u8                              D_801EB05B[];
extern u8                              D_801EB068[];
extern u8                              D_801EB075[];
extern u8                              D_801EB082[];
extern volatile u16                    D_801EB09C[][10]; /* Event-script records (10 halfwords each) in high RAM. */
extern u8                              s_BattlePanelYOffsets[];
extern s32                             D_801EB08F;
/* g_BattlePanelOffsets + 1: Battle_TurnAbilityLoad only, the sum changes its bytes */
extern s8                              D_801EB0B1[];
extern u8                              D_801EB109[];
extern Callback                        g_BattlePartyModeHandlers[];
extern void (*g_BattlePartyMode3StepHandlers[])();
extern Callback         g_BattlePartyCharacterStepHandlers[]; /* Local-state dispatch tables in high RAM. */
extern Callback         g_BattlePartyDragonFormCharacterHandlers[];
extern u8               s_BattleCharacterSprites[];
extern s32              D_801EB198;
extern Callback         g_BattleTaskStepHandlers[];
extern Callback         g_BattlePartyHitStepHandlers[];
extern Callback         g_BattlePartyDamagePhaseHandlers[];
extern Callback         g_BattlePartyRecoilPhaseHandlers[];
extern Callback         g_BattlePartyKnockoutStepHandlers[];
extern Callback         g_BattlePartyKnockoutPhaseHandlers[];
extern Callback         g_BattlePartyHPChangeStepHandlers[];
extern Callback         g_BattlePartyCastStepHandlers[];
extern u8               g_BattleCharacterStepIds[0x28];
extern u8               D_801EB23C[];
extern Callback         g_BattlePartyActionStepHandlers[];
extern Callback         g_BattlePartyMode10StepHandlers[];
extern Callback         g_BattlePartyItemStepHandlers[];
extern Callback         g_BattlePartyDragonFormStepHandlers[];
extern Callback         g_BattleUpdateEnemiesHandlers[];
extern Callback         D_801EB298[];
extern u8               D_801EB35C[];
/* Party formation weights: one byte per slot in the formation, two slots per
 * formation in the first table and three in the second (Battle_PickFormationTarget). */
extern u8               s_BattlePartialPartyTargetWeights[3][2];
extern u8               s_BattleFullPartyTargetWeights[6][3];
extern Callback         g_BattleEnemyModeHandlers[];
extern Callback         g_BattleEnemyEntranceStepHandlers[];
extern Callback         g_BattleEnemyAppearStepHandlers[];
extern Callback         g_BattleEnemyEntryMoveStepHandlers[];
extern Callback         g_BattleEnemyMode3StepHandlers[];
extern Callback         g_BattleEnemyStrikeStepHandlers[];
extern Callback         g_BattleEnemyHitStepHandlers[];
extern Callback         g_BattleEnemyDamagePhaseHandlers[];
extern Callback         g_BattleEnemyRecoilPhaseHandlers[];
extern Callback         g_BattleEnemyDefeatStepHandlers[];
extern Callback         g_BattleEnemyHPChangeStepHandlers[];
extern Callback         g_BattleEnemyCastStepHandlers[];
extern Callback         g_BattleEnemyActionStepHandlers[];
extern Callback         g_BattleEnemyEscapeStepHandlers[];
extern u8               s_BattleBattlerStepIds[];
/* Effect-type tables: the offset the effect starts at, and the cue byte per
 * type and step (Battle_StartPoseActor). */
extern u8               D_801EB4A4[];
extern u8               D_801EB4B0[];
extern u16              D_801EB4C8;
extern u16              D_801EB4CC;
extern s32              D_801EB4D0;
extern u32              D_801EB4D4;
extern BattleEventSlot* D_801EB4DC;
extern BattleRank       D_801EB550[];
extern PartyMember      s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT]; /* Alternate local work entries. */
extern u8               D_801EBF04;
extern BattleEffect* volatile D_801EC2E0;
extern u8  D_801EC2E4;
/* kept: the overlays disagree on the sign of the defense word here, and Battle_PartyDamageStart's evasion update moves its code through the typed member. */
extern u16 D_801EC2EE;
extern u8  D_801EC303;

void               Battle_RunEnemyEvents(void);
void               Battle_ApplyQueuedHit(void);
u16                func_800A2AE0(u8 arg0);
void               Battle_AddStatus(u32 battler_index, u32 status_mask);
void               Battle_CureStatus(u32 battler_index, u32 status_mask);
u8                 func_800A3DF8(u32 battler_index, u32 selection_type);
s32                Battle_RollDeathTouch(void);
s32                func_800AA368(void);
void               func_800AB910(void);
s32                func_800ABBA4(void);
void               Battle_PlaceEnemyPanels(void);
void               func_800AD074(u8 bit_index);
s32                Battle_StartActionEffect(u8 battler_index, s32 work_ptr);
/* defined by the battle/battle/15 chain */
extern s32         D_80145FB4;
void               func_800C1804(void);
void               func_800C1810(void);
void               func_800C181C(void);
void               func_800C18FC(void);
void               func_800C19B4(void);
void               func_800C19BC(void);
void               func_800C1A34(void);
void               func_800C1A54(void);
void               func_800C1AA8(void);
void               func_800C1B40(void);
void               func_800C1B6C(void);
void               func_800C1B84(void);
void               func_800C1BEC(void);
void               func_800C1C58(void);
void               func_800C1C98(void);
void               func_800C1CC4(void);
void               func_800C1CD8(void);
void               func_800C1D30(void);
void               func_800C1D54(void);
void               func_800C1D88(void);
void               func_800C1DB0(void);
void               func_800C1DC4(void);
void               func_800C1E2C(void);
void               func_800C1EA0(void);
void               func_800C1EB0(void);
void               func_800C26D4(void);
void               func_800C2FF4(void);
void               Battle_DispatchStep(void);
extern void        Battle_OpenPanels(void);
void               Battle_WaitForUI(void);
void               Battle_InitPanels(void);
void               Battle_EnterIntro(void);
extern void        Battle_UpdateCommands(void);
extern void        Battle_StartCommands(void);
extern void        Battle_NextCommandMember(void);
extern void        Battle_ReadCommandMenu(void);
extern void        Battle_UpdateCommandPanel(void);
extern void        Battle_ShrinkCommandPanel(void);
extern void        Battle_DrawEntrances(void);
extern void        Battle_GrowCommandPanel(void);
extern void        Battle_RunCommand(void);
extern void        Battle_StartDefend(void);
extern void        Battle_ArmCommands(void);
extern void        Battle_UpdateTurnSetup(void);
extern void        Battle_TurnSetupBegin(void);
extern void        Battle_TurnSetupEnemyMessages(void);
extern void        Battle_TurnSetupWait(void);
extern void        Battle_UpdateTurns(void);
extern void        Battle_RunTurnNext(void);
extern void        Battle_TurnNextPick(void);
extern void        Battle_TurnNextStart(void);
extern void        Battle_RunTurnAction(void);
extern void        Battle_TurnActionPass(void);
extern void        Battle_TurnActionAttack(void);
extern void        Battle_RunTurnActionEscape(void);
extern void        Battle_TurnEscapeStart(void);
extern void        Battle_TurnEscapeWait(void);
extern void        Battle_RunTurnActionAbility(void);
extern void        Battle_SelectAbility(void);
extern void        Battle_TurnAbilityLoad(void);
extern void        Battle_TurnAbilityStart(void);
extern void        Battle_RunTurnActionItem(void);
extern void        Battle_TurnItemName(void);
extern void        Battle_TurnItemLoad(void);
extern void        Battle_TurnItemStart(void);
extern void        Battle_RunTurnEffect(void);
extern void        Battle_TurnEffectPlay(void);
extern void        Battle_TurnEffectKeyOff(void);
extern void        Battle_EndEffectLoad(void);
extern void        Battle_RunTurnLearn(void);
extern void        Battle_TurnLearnTest(void);
extern void        Battle_TurnLearnMessage(void);
extern void        Battle_TurnEnemyMessages(void);
extern void        Battle_TurnEnd(void);
void               Battle_ResetFocusCounter(void);
extern void        Battle_UpdateRoundEnd(void);
extern void        Battle_RunRoundEndBegin(void);
extern void        Battle_RoundEndStartRound(void);
extern void        Battle_RoundEndAdvance(void);
extern void        Battle_RoundEndStatuses(void);
extern void        Battle_WaitVoiceSlots(void);
extern void        Battle_UpdateResult(void);
extern void        Battle_RunResultFormEnd(void);
extern void        Battle_ResultFormEndBegin(void);
extern void        Battle_ResultFormEndSpawn(void);
extern void        Battle_LoadEndOverlay(void);
extern void        Battle_RunResultVictory(void);
extern void        Battle_ResultVictoryStart(void);
extern void        Battle_ResultVictoryWait(void);
extern void        Battle_RunResultDefeat(void);
extern void        Battle_ResultDefeatStart(void);
extern void        Battle_ResultDefeatWait(void);
extern void        Battle_RunResultReload(void);
extern void        Battle_ReloadPartySprites(void);
extern void        Battle_ReloadAreaAudio(void);
extern void        Battle_WaitAreaReload(void);
extern void        Battle_RunResultWriteBack(void);
extern void        Battle_ReloadFieldText(void);
extern void        Battle_ReloadMusicBank(void);
extern void        Battle_WriteBackParty(void);
extern void        Battle_ResultWaitWindow(void);
void               Battle_DrawPartyPanel(s16 x, s16 y);
void               Battle_DrawPanels(s16 x, s16 y);
void               Battle_DrawMessagePanelFrame(s32 x, s32 y);
void               func_801D8450(u32 panel_index);
void               Battle_DrawEnemyPanel(s16 x, s16 y, s32 slot);
void               Battle_DrawEnemyNamePanel(s32 x, s32 y, s32 slot);
void               func_801D8DF8(s16 x, s16 y, u8 index);
void               Battle_OpenPartyPanel(u8 index);
void               func_801D9388(u8 index);
void               func_801D93E4(u8 mode);
void               func_801D9428(u8 index);
void               Battle_DrawSmallNumber(s32 x, u32 y, s32 clut_index, s32 text_value);
void               Battle_DrawNumber(s16 x, s16 y, u8 palette, u16 value);
void               Battle_DrawDamageLabel(s32 x, s32 y, s32 palette, s32 label);
void               Battle_DrawDimOverlay(void);
void               Battle_DrawFadeTile(s16 x, s16 y, u8 size_index);
void               Battle_DrawFrameBevel(s16 x, s16 y, s32 shape_index, s32 shade);
void               Battle_DrawWindowTile(s16 x, s16 y, u8 template_index, u8 shade);
void               func_801EA59C(u8* counter, s16* budget_max, u32 unused_a, u32 unused_b, s16* share, u8* budget, s16* step, u8* clear_flag);
void               Battle_DrawTile(s16 x, s16 y, u8 template_index, u16 packed_color, u8 semi_trans);
void               Battle_DrawGaugeBar(s32 x, s32 y, s32 width, s32 cap_width, u8 variant);
void               Battle_DrawStatLabel(s32 x, s32 y, s32 label);
void               Battle_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
void               Battle_DrawBlendedLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
void               Battle_DrawPanelLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
u8                 func_801DA69C(u32 enemy_index);
void               Battle_BuildCommandOrder(void);
u8                 Battle_FlagPreemptiveTurns(void);
void               Battle_ClearTurnRecords(void);
u8                 Battle_CanBattlerCommand(u32 battler_index);
u8                 Battle_CanBattlerAct(u32 battler_index);
u32                Battle_ApplyDamage(u8 attacker_slot, u8 target_slot);
void               Battle_SetPoisonDamage(u32 battler_index);
void               Battle_CopyCharactersToMembers(void);
void               Battle_QueueAttackCommands(void);
void               func_801DD3CC(PartyMember* work);
u8                 Battle_CanPartyReprisal(void);
void               Battle_UpdateBlink(void);
void               Battle_SaveMemberStats(u32 battler_index);
void               Battle_SpawnActorEffects(void);
u8                 Battle_RollStatusRecovery(u32 battler_index);
u8                 Battle_RestoreItem(u32 counter_index, u32 packed_value);
void               Battle_StartBattlerGhosts(void);
void               Battle_UpdateEvents(void);
void               Battle_SetSlotEvent(u32 slot, u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload);
void               Battle_DoNothing_801DE690(void);
extern void        func_801DE698(void);
extern void        func_801DE754(void);
void               Battle_DoNothing_801DE7FC(void);
void               Battle_ClearEventSlots(void);
void               Battle_AddMessage(s8 index, s8 record_type, u8* text);
u8                 Battle_HasPendingMessages(void);
void               Battle_SetTextPartyName(u32 party_slot);
void               Battle_SetTextEnemyName(u32 enemy_index);
void               Battle_ShowMessage(s32 message_slot);
void               Battle_PlayVictorySE(void);
void               Battle_QueueScriptMessage(u32 script_index, u32 event_index);
void               Battle_UpdateParty(void);
void               Battle_UpdatePartyActors(void);
u8                 Battle_IsEnemyBlocked(void);
u8                 Battle_IsEnemyBlockedOnce(void);
void               Battle_OpenPanel(void);
void               Battle_GetTurnCursor(u32 battler_index);
void               Battle_QueueEvent(u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload);
void               Battle_PartyModeInit(void);
extern void        Battle_PartyDoNothing(void);
extern void        func_801DF3B8(void);
extern void        Battle_PartyRunIdle(void);
extern void        Battle_PartyStartTargetFlash(void);
extern void        Battle_PartyRunTargetFlash(void);
void               Battle_PartyRunCharacterStep(void);
void               Battle_PartyStartCharacterAnim(void);
extern void        Battle_PartyRunTaskStep(void);
extern void        Battle_PartyPlayStrikeSEAfterAnim(void);
extern void        Battle_PartyEndStrike(void);
extern void        Battle_PartyRunHit(void);
void               func_801DFC20(void);
extern void        Battle_PartyRunDamage(void);
extern void        Battle_PartyDamageStart(void);
void               Battle_PartyWaitHitAnim(void);
extern void        Battle_PartyDamageEnd(void);
void               Battle_PartyRunRecoil(void);
extern void        Battle_PartyRecoilStart(void);
extern void        Battle_PartyRecoilSlide(void);
extern void        Battle_PartyRecoilApply(void);
extern void        Battle_PartyRecoilWaitAnim(void);
extern void        Battle_PartyRunKnockout(void);
extern void        Battle_PartyKnockoutStart(void);
void               Battle_RebuildPartyStats(void);
extern void        Battle_PartySurviveWithOneHP(void);
extern void        Battle_PartyEnterMode3(void);
extern void        Battle_PartyKnockoutBreakGear(void);
void               Battle_PartyRunKnockoutPhase(void);
extern void        Battle_PartyKnockoutFormEnd(void);
extern void        Battle_PartyKnockoutRelease(void);
void               Battle_PartyRunHPChange(void);
extern void        Battle_PartyApplyHPChange(void);
extern void        Battle_PartyEndHPChange(void);
void               Battle_PartyRunCast(void);
extern void        Battle_PartyStartCast(void);
extern void        Battle_PartyPlayCastSE(void);
extern void        Battle_PartyAdvanceMode(void);
extern void        Battle_PartyRunAction(void);
extern void        Battle_PartyWaitAnimNextStep(void);
extern void        Battle_PartyPayCommandAP(void);
extern void        Battle_PartyDoNothing_801E1ADC(void);
extern void        Battle_PartyStepAnim(void);
extern void        Battle_PartySetBlocked(void);
extern void        Battle_PartyDoNothing_801E1B5C(void);
void               Battle_PartyRunMode10(void);
extern void        func_801E1BA8(void);
extern void        Battle_PartyEnterMode2(void);
extern void        func_801E1C78(void);
void               Battle_PartyRunItem(void);
extern void        Battle_PartyStartItemAnim(void);
extern void        Battle_PartyEnterAction(void);
void               Battle_PartyRunDragonFormStep(void);
extern void        Battle_PartyStartFormEffect(void);
extern void        Battle_PartyPlayStrikeSE(void);
extern void        Battle_PartyEndFormEffect(void);
void               Battle_UpdateEnemies(void);
void               Battle_UpdateEnemyActors(void);
void               Battle_ChooseEnemyAction(u8 battler);
void               Battle_DispatchEnemyMode(void);
extern void        Battle_EnemyModeInit(void);
extern void        Battle_EnemyRunEntrance(void);
extern void        Battle_EnemyRunAppear(void);
extern void        Battle_EnemyStartAppear(void);
extern void        Battle_EnemyGrowIn(void);
extern void        Battle_EnemyRunEntryStep(void);
extern void        Battle_EnemyStartEntryMove(void);
extern void        Battle_EnemyRunEntryMove(void);
extern void        Battle_EnemyStartTargetFlash(void);
extern void        Battle_EnemyRunTargetFlash(void);
extern void        Battle_EnemyPlayStrikeSEAfterAnim(void);
extern void        Battle_EnemyEndStrike(void);
extern void        Battle_EnemyDamageStart(void);
extern void        Battle_EnemyNextSubStepAfterAnim(void);
extern void        Battle_EnemyDamageEnd(void);
extern void        Battle_EnemyRecoilStart(void);
extern void        Battle_EnemyRecoilSlide(void);
extern void        Battle_EnemyRecoilApply(void);
extern void        Battle_EnemyRecoilWaitAnim(void);
extern void        Battle_EnemyRunDefeat(void);
extern void        Battle_EnemyStartDefeatEffect(void);
void               Battle_EnemyGrowDefeat(void);
extern void        Battle_EnemyFlashDefeat(void);
extern void        Battle_EnemyShrinkDefeat(void);
void               Battle_EnemyRunHPChange(void);
extern void        Battle_EnemyApplyHPChange(void);
extern void        Battle_EnemyEndHPChange(void);
extern void        Battle_EnemyStartCast(void);
extern void        Battle_EnemyPlayCastSE(void);
extern void        Battle_EnemyAdvanceMode(void);
extern void        Battle_EnemyWaitAnimNextStep(void);
extern void        Battle_EnemyPayCommandAP(void);
extern void        func_801E4ECC(void);
extern void        Battle_EnemyStartEscape(void);
extern void        func_801E50C0(void);
extern void        Battle_EnemyEndEscape(void);
void               Battle_RunDesertDefeat(void);
void               Battle_EndDesertDefeat(void);
void               Battle_UpdateEffects(void);
extern void        Battle_DoNothing_801E5AEC(void);
/* Battle_RunBattlerEffect */
void               Battle_RunBattlerEffect(void);
/* Battle_RunMagicEffect */
extern void        Battle_RunMagicEffect(void);
/* Battle_RunBossEffect */
extern void        Battle_RunBossEffect(void);
extern void        Battle_UpdateDamageNumber(void);
extern void        Battle_StartDamageNumber(void);
extern void        Battle_HoldDamageNumber(void);
extern void        Battle_RiseDamageNumber(void);
extern void        Battle_BounceDamageNumber(void);
extern void        Battle_EndDamageNumber(void);
extern void        Battle_UpdateScreenFlash(void);
extern void        Battle_StartScreenFlash(void);
extern void        Battle_RaiseScreenFlash(void);
extern void        Battle_LowerScreenFlash(void);
/* Battle_UpdatePoseActor */
extern void        Battle_UpdatePoseActor(void);
extern void        Battle_UpdateScreenFade(void);
extern void        Battle_StartScreenFade(void);
extern void        Battle_RaiseScreenFade(void);
extern void        Battle_HoldScreenFade(void);
extern void        Battle_DispatchScreenEffectMode(void);
extern void        func_801E6B28(void);
extern void        Battle_ScreenFlashWaitAnim(void);
extern void        Battle_ScreenFlashCountdown(void);
void               Battle_UpdateAilmentActor(void);
extern void        Battle_WaitAilment(void);
extern void        Battle_StartAilmentActor(void);
extern void        Battle_RestartAilmentActor(void);
extern void        Battle_RunAilmentActor(void);
extern void        Battle_WaitAilmentEffect(void);
/* Battle_UpdateBattlerGhost */
void               Battle_UpdateBattlerGhost(void);
void               Battle_DispatchAilmentMode(void);
extern void        Battle_GhostStart(void);
extern void        Battle_GhostWait(void);
extern void        Battle_GhostLoad(void);
extern void        Battle_GhostApply(void);
extern void        Battle_GhostGrow(void);
void               Battle_UpdateFormChange(void);
extern void        Battle_StartFormChange(void);
extern void        Battle_WaitFormChange(void);
extern void        Battle_StartCharacterLoad(void);
void               Battle_RebuildFormBattler(void);
extern void        Battle_EndFormChange(void);
void               Battle_UpdateFormRestore(void);
void               Battle_PlaceAilmentActor(void);
u8                 Battle_NextAilment(void);
extern void        Battle_UpdatePartyPanel(void);
void               Battle_SlideInPartyPanel(void);
void               Battle_HoldPartyPanel(void);
extern void        Battle_UpdateMenuRowsPanel(void);
extern void        Battle_DrawMenuPanels(void);
extern void        Battle_AnimatePanels(void);
extern void        func_801E943C(void);
void               func_801E949C(void);
extern void        func_801E94D0(void);
extern void        Battle_DoNothing_801E9530(void);
extern void        Battle_DrawEventPanelMessage(void);
extern void        Battle_UpdateEnemyPanel(void);
extern void        Battle_StartEnemyPanel(void);
extern void        Battle_ShowEnemyPanel(void);
extern void        Battle_PlaceEnemyPanel(void);
extern void        Battle_UpdateMemberPanel(void);
extern void        Battle_SetPanelGauges(void);
extern void        Battle_ShowMemberPanel(void);
extern void        Battle_MovePanel(void);
void               Battle_UpdateEventPanel(void);
extern void        Battle_SlideInEventPanel(void);
extern void        Battle_DoNothing_801EA76C(void);
extern void        Battle_SlideOutEventPanel(void);
void               Battle_UpdateMessagePanel(void);
extern void        Battle_WaitMessage(void);
extern void        Battle_SlideInMessagePanel(void);
extern void        Battle_HoldMessagePanel(void);
extern void        Battle_SlideOutMessagePanel(void);
extern void        Battle_DoNothing(void);
void               Battle_BuildTurnOrder(void);
void               Battle_CancelTurn(u8 battler_index);
void               Battle_DrawEventPanelFrame(s32 x, s32 y);
void               Battle_StepGaugeScale(u8* scale, s16* max_value, s16* last_max, s16* value, s16* target, u8* delta, s16* steps, s8* direction);
void               func_801EA530(u8* active_flag, u32, u32, u32, s16* share, u8* budget, s16* counter, u8* clear_flag);
extern volatile u8 D_801F0000[];
/* The effect entry points this overlay calls by their fixed address. */
void               func_801EEEC8(void);

/* Drain 0x2000 from the battle work counter; at zero set flags bit 6 and
 * advance the spad step. */
static inline void Battle_DrainWorkCounter(void) {
    PartyMember* work;

    work = g_BattleEffectBattler;
    if (work->scale.x != 0) {
        work->scale.x -= 0x2000;
    } else {
        work->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(PartyMember)->header.mode++;
    }
}

/* Advance the work coordinates and run the overlay tail update. */
static inline void Battle_AdvanceCoords(u8 (*tail_update)(void)) {
    PartyMember* member;
    u8           timer;

    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 0) {
        SELF(PartyMember)->timer = 4;
        SELF(PartyMember)->sub.step += 1;
    }
    member = SELF(PartyMember);
    member->pos.x.fixed += member->work[0];
    member->pos.y.fixed += member->work[1];
    tail_update();
}

/* Seed the battle mode tuple with five and the selected element. */
static inline void Battle_SetEnding(u32 value) {
    s32 ending_third;
    u32 ending_second;
    s32 ending_first;

    ending_third                       = 2;
    ending_first                       = 0;
    BATTLE_ENDING_BYTES[ending_first]  = 5u;
    ending_second                      = 1;
    BATTLE_ENDING_BYTES[ending_second] = value;
    BATTLE_ENDING_BYTES[ending_third]  = 0u;
}

#endif
