#ifndef OVERLAY_BATTLE_BATTLE_15_H
#define OVERLAY_BATTLE_BATTLE_15_H

/* The battle/battle/15 overlay's local declarations: the command, step and damage dispatch tables, the actor views it shares with battle/battle/03 and the prototypes its units use. The common records are in battle/records. */

#include "overlays/battle/battle.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "sys/exe.h"
#include "menu/draw.h"
#include "menu/clock.h"
#include "menu/save_data.h"

/* The battle choice panel (panel task 16) while it lists one member's abilities. The setup steps the
 * pointer three records on to the cursor frame (panel task 19). */
typedef struct BattleAbilityPanel {
    u8   active;
    u8   panel;
    u8   mode;
    u8   state;
    Pos2 pos;
    u8   type; /* 0x08: as MenuChoicePanel.type */
    u8   unk_09;
    u8   member;       /* 0x0A: the party member; indexes D_801454F4 */
    u8   ability_type; /* 0x0B: Party_GetAbilities' type */
    u8   cursor;       /* 0x0C: the cursor's row */
    u8   drawn_cursor; /* 0x0D: 0xFF when none */
    u8   pad_0E[2];
    s16  first_row; /* 0x10: the first row shown */
    s16  scroll;    /* 0x12: 0xF0 or 0x10 while the list scrolls a row */
    u16  unk_14;
    u8   pad_16[0x0E];
} BattleAbilityPanel;

ASSERT_OFFSET(BattleAbilityPanel, member, 0x0A);
ASSERT_OFFSET(BattleAbilityPanel, first_row, 0x10);
ASSERT_OFFSET(BattleAbilityPanel, unk_14, 0x14);
ASSERT_SIZE(BattleAbilityPanel, MENU_PANEL_TASK_SIZE);

/* Panel task 16 in its two modes. */
typedef union BattleChoicePanel {
    MenuChoicePanel    items;
    BattleAbilityPanel abilities;
} BattleChoicePanel;

ASSERT_SIZE(BattleChoicePanel, 0x24);

/* FAKE: the callers pass the counter as volatile and the delta as s32, which the real prototype (u16*, s16) lacks. */
#define Char_AddStat                   ((s16 (*)(volatile u16*, s32))Char_AddStat)

/* retail addresses */

#define BATTLE_SELECTION_SLOT_MASK     0x7F

/* Engine helpers this target calls. The implementing bodies live in the
 * battle/battle/03 overlay; the call sites in this target fix the parameter roles
 * named in the prototypes below. */

/* The actor's target slot, signed, moved by one step before the wrap helper clamps it. */
#define ACTOR_TARGET_STEP(delta)       ((s8)g_BattleActorTurn->command.target + (delta))
#define BATTLE_ACTIVE_MESSAGE_SLOT_PTR (*(volatile void**)&g_BattleMessageSlot)
#define BATTLE_ACTIVE_MEMBER           ((PartyMember*)g_BattleMessageSlot)
/* Fixed-address bases, tables, and rodata pointers. The raw literals live only
 * here; function bodies reference these named accessors. */
#define BATTLE_LOCK_RAM_BASE           D_80150000

/* Entry table at D_8014688E with its parallel id byte table at D_8014691A:
 * thirty records of stride 0x98, type 7 marks a live entry
 * (Battle_FindActorEntry, Battle_FindActorByEntry). */
#define BATTLE_ENTRY_STRIDE            0x98
#define BATTLE_ENTRY_COUNT             30
/* The type byte of a live entry; the other types are unproven. */
#define BATTLE_ENTRY_TYPE              7

/* The hit-chance formula's quantities, in percentage points: the threshold is
 * the seeded roll's fifth over the base, capped at the max; the rate is the
 * base over the seeded roll's fifth, floored at the min. */
#define BATTLE_HIT_THRESHOLD_BASE      50
#define BATTLE_HIT_THRESHOLD_MAX       100
#define BATTLE_HIT_RATE_BASE           125
#define BATTLE_HIT_RATE_MIN            50

/* Pick the battler's step rule entry from the flagged, player and enemy tables.
 * Kept: as an inline the enemy table pointer loads into $a0 before the branch
 * (first instruction differs in both members). */
#define BATTLE_BATTLER_STEP_RULE(flagged, player, enemy)                                                  \
    do {                                                                                                  \
        u32 slot;                                                                                         \
        u8  battler;                                                                                      \
        u8  result;                                                                                       \
        battler = g_Battle.active_battler;                                                                \
        if (battler < 3u) {                                                                               \
            if ((g_Game.members[battler].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) != 0u) { \
                result = flagged[g_Battle.dragon_form];                                                   \
            } else {                                                                                      \
                result = player[g_Game.members[battler].chr.character_id];                                \
            }                                                                                             \
        } else {                                                                                          \
            slot   = (u32)battler - 3u;                                                                   \
            result = enemy[(u32)g_BattleEnemyBattlers[slot].type * 0x88u];                                \
        }                                                                                                 \
        return result;                                                                                    \
    } while (0)

/* The party formation g_PartyFormation: Battle_ApplyFormationStats applies its stat changes. */
typedef enum PartyFormation {
    PARTY_FORMATION_NORMAL  = 0x00,
    PARTY_FORMATION_ATTACK  = 0x01,
    PARTY_FORMATION_DEFENSE = 0x02,
    PARTY_FORMATION_CHAIN   = 0x03,
    PARTY_FORMATION_MAGIC   = 0x04,
    PARTY_FORMATION_REFUGE  = 0x05, /* battle/battle/03 Battle_ApplyTurnDamage tests g_PartyFormation == 5 */
} PartyFormation;

/* The selection byte g_Battle.selection: bit 7 marks an active selection, the low
 * seven bits are its slot. */
typedef enum BattleSelectionFlags {
    BATTLE_SELECTION_ACTIVE = 1 << 7,
} BattleSelectionFlags;

/* Record behind the g_Battle.action cell; +0x02 is the action id. */
typedef struct BattleSelectionAction {
    Callback handler;
    u32      unk_04;
} BattleSelectionAction;

ASSERT_SIZE(BattleSelectionAction, 0x8);

/* Player flag record of the selection table: stride 0x140, flag word at the
 * record's +0x128 (the table's base symbol D_80145FB8). */
typedef volatile struct BattleSelectionPlayer {
    volatile u32 flags; /* +0x128 */
    u8           pad_04[0x13C];
} BattleSelectionPlayer;

ASSERT_SIZE(BattleSelectionPlayer, 0x140);

typedef struct BattleStatDisplayTemplate {
    s16 max_hp;         /* 0x00 */
    s16 power;          /* 0x02 */
    s16 defense;        /* 0x04 */
    s16 agility;        /* 0x06 */
    s16 intelligence;   /* 0x08 */
    u8  resistances[9]; /* 0x0A */
    u8  pad_13[5];      /* 0x13 */
} BattleStatDisplayTemplate;

ASSERT_SIZE(BattleStatDisplayTemplate, 0x18);

/* Battle-local work record (stride 0x140 at g_Game.members). Offsets 0x24..0x4B
 * are the g_Self stores in Battle_CommandGridIconStart (retail asm byte/half/word
 * widths, matching its exact twin func_800ADA4C). +0x120/+0x124/+0x128 alias
 * D_80145FB0 (u8), D_80145FB4[i].flags (u32) and D_80145FB8[i].flags
 * (u32); 0x9F..0xA3 is the element-slot byte run Battle_GetFireResistance reads. */
typedef struct BattlePlayerDamageStatus {
    volatile u32 flags;
    volatile u32 flags_04;
    u8           pad_08[0x138];
} BattlePlayerDamageStatus;

ASSERT_SIZE(BattlePlayerDamageStatus, 0x140);

typedef struct BattleLocalOffsets {
    s16 values[4][2];
} BattleLocalOffsets;

ASSERT_SIZE(BattleLocalOffsets, 0x10);

/* Declarations and record types this target owns; the units below carried
 * the same text in their own file-local copies.
 * Evidence: tasks/types-all/decl-census.tsv, tasks/types-all/inventory.tsv. */
typedef struct BattleSlot {
    u8 slot_00;
    u8 slot_01;
    u8 slot_02;
    u8 gate_03;
} BattleSlot;

ASSERT_SIZE(BattleSlot, 0x4);

typedef struct BattleTargetSelection {
    u8   sel;
    u8   unk_01[0x0B];
    s16* record;
} BattleTargetSelection;

ASSERT_SIZE(BattleTargetSelection, 0x10);

/* One battle event packet (0x10 bytes) of the event table at 0x800E407C: the
 * table holds four packets per enemy type record, at the type record's +0x34.
 *
 * Evidence: the retail reads the packet's +0x00 with `lbu` and switches on it
 * (Battle_TriggerEnemyEvents), its +0x01 with `lbu` and switches on it (Battle_ApplyEnemyEvent),
 * its +0x02 and +0x03 with `lbu`, its +0x04 with `lbu`, its +0x06 with `lh`
 * and its +0x08..+0x0F with `lbu` (Battle_ApplyEnemyEvent). */
typedef struct BattleEventPacket {
    u8  type;        /* +0x00 the type Battle_TriggerEnemyEvents switches on to pick the trigger test */
    u8  effect_type; /* +0x01 the type Battle_ApplyEnemyEvent switches on to pick the record update */
    u8  selector;    /* +0x02 the bits that select the cells the packet updates */
    u8  value;       /* +0x03 the value the selected cells take */
    u8  choice_ai;   /* +0x04 the byte copied to the work record's +0x7E */
    u8  pad_05;
    s16 panel_id;  /* +0x06 the panel id; Battle_ApplyEnemyEvent stores it in the panel-owner table */
    u8  unk_08[8]; /* +0x08 the eight bytes copied to the work record's +0x8C */
} BattleEventPacket;

ASSERT_OFFSET(BattleEventPacket, type, 0x00);
ASSERT_OFFSET(BattleEventPacket, effect_type, 0x01);
ASSERT_OFFSET(BattleEventPacket, selector, 0x02);
ASSERT_OFFSET(BattleEventPacket, value, 0x03);
ASSERT_OFFSET(BattleEventPacket, choice_ai, 0x04);
ASSERT_OFFSET(BattleEventPacket, panel_id, 0x06);
ASSERT_OFFSET(BattleEventPacket, unk_08, 0x08);
ASSERT_SIZE(BattleEventPacket, 0x10);

/* What makes an event packet trigger (BattleEventPacket.type). The once-only types trigger at most once per
 * battle; the REPEAT types trigger at every hit. */
typedef enum BattleEventTrigger {
    BATTLE_EVENT_HIT_FIRE             = 0,
    BATTLE_EVENT_HIT_FROST            = 1,
    BATTLE_EVENT_HIT_ELECTRIC         = 2,
    BATTLE_EVENT_HIT_EARTH            = 3,
    BATTLE_EVENT_HIT_WIND             = 4,
    BATTLE_EVENT_HIT_HOLY             = 5,
    BATTLE_EVENT_HIT_PSIONIC          = 6,
    BATTLE_EVENT_HIT_DEATH            = 7,
    BATTLE_EVENT_HIT_STATUS           = 8,
    BATTLE_EVENT_HIT_BY_ABILITY       = 9,
    BATTLE_EVENT_HIT_BY_ATTACK        = 10,
    BATTLE_EVENT_BLINDED              = 22,
    BATTLE_EVENT_POISONED             = 23,
    BATTLE_EVENT_NO_DROP              = 24,
    BATTLE_EVENT_REPEAT_HIT_FIRE      = 33,
    BATTLE_EVENT_REPEAT_HIT_FROST     = 34,
    BATTLE_EVENT_REPEAT_HIT_ELECTRIC  = 35,
    BATTLE_EVENT_REPEAT_HIT_BY_ATTACK = 36,
    BATTLE_EVENT_LETHAL_HIT           = 37,
} BattleEventTrigger;

/* The enemy record of the encounter block from its event packets (+0x34) on: ENEMY_AI_COUNT packets, then the rest of
 * the Enemy record. The address view of the cell that Enemy.ai covers; retail addresses it as a constant. */
typedef struct BattleEnemyEvents {
    BattleEventPacket packets[ENEMY_AI_COUNT];
    u8                unk_40[ENEMY_STRIDE - ENEMY_AI_COUNT * sizeof(BattleEventPacket)];
} BattleEnemyEvents;

ASSERT_SIZE(BattleEnemyEvents, ENEMY_STRIDE);

#define BATTLE_ENEMY_EVENTS MEM_PTR(BattleEnemyEvents, 0x800E407Cu)

typedef struct BattleSelectionState {
    volatile u8 active_count; /* +0x00 */
    volatile u8 unk_01[0xA3];
    volatile u8 selection_index; /* +0xA4 */
} BattleSelectionState;

ASSERT_SIZE(BattleSelectionState, 0xa5);

/* Shared battle-template stats, one row (stride 0x78) per battler slot. The
 * magic-defense path copies three defense values out of this table. */
typedef struct BattleTemplateStats {
    u32 defense[3]; /* 0x00 */
    u8  pad_0C[0x6C];
} BattleTemplateStats;

ASSERT_SIZE(BattleTemplateStats, 0x78);

/* The same cell read without the reload is g_BattleWorkCell: Battle_CureStatus's
 * save/restore keeps the plain word. A second name is the only form that keeps
 * the retail `lui`/`sw` pairs; the address is an `alias:true` row of the image's table in config/symbols/<image>.toml. */
extern u32 g_BattleWorkCell;

extern StepHandlers3   g_BattleGeneIconStepHandlers;
extern StepHandlers3   D_800969A0;
extern StepHandlers3   D_800969AC;
extern StepHandlers3   g_BattleCommandGridIconStepHandlers;
extern ModeHandlers5   g_BattleChoicePanelModeHandlers;
extern StepHandlers3   g_BattleAPPanelStepHandlers;
extern volatile u8     D_80096A04[4];
extern StepHandlers3   g_BattleChoiceBoxesStepHandlers;
extern StepHandlers5   g_BattleGeneListStepHandlers;
/* Main-executable battle state consumed by target-local lifts. */
extern char            D_80096A28[];
extern char            D_80096A2C[];
extern StepHandlers3   g_BattleCommandListStepHandlers;
extern StepHandlers3   g_BattleCommandGridStepHandlers;
extern char            D_80096A54[];
extern Callback        g_BattleAttackCommandStepHandlers[7];
extern Callback        g_BattleAbilityCommandStepHandlers[17];
extern Callback        g_BattleExamineStepHandlers[4];
extern Callback        g_BattleItemCommandStepHandlers[12];
extern Callback        g_BattleItemTargetModeHandlers[5];
extern Callback        g_BattleItemTargetSideModeHandlers[4];
extern Callback        g_BattleEquipChoiceModeHandlers[4];
extern Callback        g_BattleEquipItemModeHandlers[5];
void                   Effect_ShakeScreen(void);
extern Callback        g_BattleEquipCommandModeHandlers[4];
extern u8              D_800B44B0[];
extern u8              D_800B44B8[];
extern Callback        g_BattleEscapeCommandStepHandlers[3];
extern Callback        D_800B44D4[4];
extern Callback        g_BattleEscapeScrollModeHandlers[3];
extern u8*             D_800B470C[4];
extern Callback        g_BattleItemEffects[130];
extern u8              g_BattleEscapeThresholds[];
extern u8              g_BattleAbilityEffectIds[];
extern s8              D_800B4924[];
extern u16             D_800B492C[16];
/* Overlay data and routines the sources use; names are the retail addresses. */
extern s16             D_800B494C[8];
extern s16             D_800B495C[8];
extern s16             D_800B496C[8];
extern s16             D_800B497C[8];
extern s16             g_BattleDamageVariance[8];
extern u16*            g_BattleDragonArchives[26][2];
extern u16             g_BattleDragonArchiveRowsA[6][20];
extern u16             g_BattleDragonArchiveSoloA[2];
extern u16             g_BattleDragonArchiveRowB[20];
extern u16             g_BattleDragonArchiveSoloB[2];
extern u16             g_BattleDragonArchiveRowsC[6][20];
extern u8              g_DragonFormMessageIds[28];
extern Callback        g_BattleGeneStepHandlers[7];
extern Callback        g_BattleGeneLoadStepHandlers[2];
extern Callback        g_BattleGeneChoiceStepHandlers[5];
extern Callback        g_BattleGeneLeftListStepHandlers[7];
extern Callback        g_BattleGeneGridStepHandlers[5];
extern Callback        g_BattleGeneRightListStepHandlers[7];
extern Callback        g_BattleGeneStep6Handlers[7];
extern u8              D_800B4D7C[18][14];
extern u8              D_800B4E78[5][5];
extern u8              s_BattleAffinityLevelBonus[5];
extern u8              D_800B4E99[5];
extern u8              D_800B4E9E[5];
extern DragonFormStats g_DragonFormStats[21];
extern u8              g_BattleFormAbilityIds[21][8];
extern u16             g_BattleEnemyPanelOrigins[4][2];

extern u8          D_800B70AC[];
extern PartyMember s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT];
extern Callback    g_BattleJumpAttackStepHandlers[7];
extern Callback    D_800B50CC[2];
extern Callback    g_BattleUpdateAfterimageHandlers[2];
extern u8          D_800B50DC[];
extern u8          D_800B50E4[];
extern u16         D_800B50EC[][7];
extern Callback    g_BattleLoadScriptedEncounterHandlers[];
/* The entry `offset` bytes into the effect module g_BattleEffectModule, where an archive loads,, or in the boss image g_BattleBossModule. */
extern u8          g_BattleEffectModule[];
#define BATTLE_EFFECT_ENTRY(offset) ((Callback)(g_BattleEffectModule + (offset)))
extern u8 g_BattleBossModule[];
#define BATTLE_BOSS_ENTRY(offset) ((Callback)(g_BattleBossModule + (offset)))
extern BattleSelection       g_BattleSelections[];
extern BattleSelectionAction D_800B65FC[];
extern u8                    D_800B6BF0[4];
extern Callback              g_BattleEffectActorModeHandlers[4];
extern u8                    g_BattlePanelUV[];
extern u8                    s_BattleCellRowCount[8];
extern u8                    s_BattleCellRowDivisor[8];
extern u8                    s_BattleCellRowScale[8];
extern u8                    D_800B6C40[12];
extern u8                    D_800B6C4C[28];
extern u8                    D_800B6C68[12];
extern u8                    D_800B6C74[28];
extern BattleLocalOffsets    D_800B6C90[7];
extern u8                    D_800B6D00[28];
extern volatile u32          D_800B6D1C[1];
extern volatile u16          g_BattleChoiceBoxMarker[4];
extern volatile u16          g_BattleChoiceFixedMarker[4];
extern u8                    g_BattleChoiceLabels[3][6];
extern SpriteRunPart         s_BattleFrameLeftRun[4];
extern SpriteRunPart         s_BattleFrameRightRun[4];
extern u8                    s_BattleFrameTitles[2][5];
extern u8                    s_BattleAbilityIcon[25];
extern SpriteRunPart         s_BattleAbilityLine1Run[4];
extern SpriteRunPart         s_BattleAbilityLine2Run[4];
extern SpriteRunPart         s_BattleAbilityLine1FlagRun[4];
extern SpriteRunPart         s_BattleAbilityLine2FlagRun[4];
/* The panel slots' palette and sprite blocks; Battle_DrawUseEquipBoxes hands their
 * addresses to func_8014F800 and UI_SpriteDrawRun. */
extern SpriteRunPart         s_BattlePanelSelectedMarker[2];
extern SpriteRunPart         s_BattlePanelUnselectedMarker[2];
extern SpriteRunPart         s_BattlePanelValueRun[14];
extern Callback              g_BattlePanelModeHandlers[6];
extern Callback              g_BattleInventoryPanelStepHandlers[5];
extern Callback              g_BattleAbilityListPanelStepHandlers[3];
extern Callback              g_BattleEquipComparePanelStepHandlers[4];
extern Callback              g_BattleEquipChoicePanelHandlers[4];
extern char*                 D_800B6EC4[];
extern char*                 D_800B6ED4;

/* The stat labels, slot icons and slot categories inside the panel data block, then the
 * second label block. */
typedef struct BattlePanelEquipTables {
    u8 stat_labels[4][6];
    u8 slot_icons[8];
    u8 slot_categories[6];
    u8 pad_26[2];
    u8 rest[0x3C];
} BattlePanelEquipTables;

ASSERT_SIZE(BattlePanelEquipTables, 0x64);

extern BattlePanelEquipTables            s_BattlePanelEquipTables;
extern char                              s_BattlePanelUseLabel[4];
extern char                              s_BattlePanelEquipLabel[5];
extern u8                                s_BattleEquipment[6];
extern u8                                D_800B6F58;
extern u8                                D_800B6F5C;
extern s8                                D_800B6F60[];
extern s8                                D_800B6F61;
extern s8                                D_800B6F62;
extern s8                                D_800B6F63;
extern s8                                D_800B6F64;
extern s8                                D_800B6F69;
extern s8                                D_800B6F6B;
extern s8                                D_800B6F6C;
extern u8                                D_800B7070[][6]; /* Flag bytes read back by the panel: one u8 per table entry. */
extern u8                                D_800B7088[][2]; /* Flag bytes cleared at a two-byte stride. */
extern u8                                D_800B70B8[];
extern u16                               D_800E405E;
/* Playable-character records are byte-addressed; each typed record is 0xA4 bytes. */
extern volatile u32                      D_80144F60[];
extern u8                                D_801454FD; /* plain: Battle_SelectItem stores it outside the volatile order */
extern volatile u8                       D_801454FE;
extern volatile u8                       D_801454FF;
extern BattleSlot                        g_BattleTargetRows[];
extern BattleSlot                        D_80145518[];
extern u8                                D_8014551B;
/* Battler base halfwords, one u16 per 0x140-byte player record. */
extern u16                               D_80145FAA[];
extern u8                                D_80145FB2;
extern volatile BattlePlayerDamageStatus D_80145FB4[];
/* Selection row table: player rows for slots 0-2, indexed by battler slot. */
extern BattleSelectionPlayer             D_80145FB8[];
extern s8                                D_80145FBD;
extern s8                                D_80145FBE;
extern s8                                D_80145FBF;
extern s8                                D_80145FC0;
extern s8                                D_80145FC1;
extern s8                                D_80145FC2;
extern s8                                D_80145FC3;
/* FAKE: g_Battle.ui_step as a global of its own; the sites that use it match only with a separate symbol. */
extern volatile u8                       g_BattleUIStep;

extern BattleSelectionState      D_801462F0_state;
/* FAKE: g_Battle.active_battler as a global of its own; the sites that use it match only with a separate symbol. */
extern volatile u8               g_BattleActiveBattler;
/* Per-access views of a symbol at the same address, named by an `alias = true` row in config/symbols/<image>.toml (this image's
 * table or battle/battle/03's). Units that need retail's separate %hi/%lo pair for one cell use them; a cast of the
 * canonical symbol merges the pair and changes the bytes. */
extern u8                        g_BattleActiveBattler_nv;
/* FAKE: g_Battle.target as a global of its own; the sites that use it match only with a separate symbol. */
extern volatile u8               g_BattleTarget;
extern u8                        g_BattleTarget_nv;
extern u16                       D_801463B4;
/* D_80148570: g_UIPanelTasks[16] under its own symbol, in the item mode or the ability mode. */
extern BattleChoicePanel         g_BattleChoicePanel;
extern u8                        D_80148594;
extern u16                       D_80148598;
extern u16                       D_8014859A;
extern volatile u8               D_801485B8;
extern s8                        D_801485B9;
extern s8                        D_801485BA;
extern s16                       D_801485BC;
extern s16                       D_801485BE;
extern s16                       D_801485CA;
extern u8*                       D_801485D8;
extern volatile u16              D_801485EC;
extern s16                       D_801485EE;
extern volatile s16              D_80148628;
extern volatile u16              D_8014862A;
extern volatile u8               D_8014862F;
extern volatile u8               D_80148654;
extern u8                        D_80148656;
/* Proven game-RAM base for battle state (0x80140000). Battle_ResetPartyStats already
 * references it through a local extern of this exact type. */
/* Handle ring slot array: one u32 per 8-byte record (func_800A60DC writes
 * g_BattleMessages[(D_801EC328 - 1) & 0xF].text). */
extern volatile u8               D_80150000[];
extern u8*                       g_ItemCategoryIds[];
extern u8*                       g_ItemCategoryCounts[];
extern char                      g_MenuInventoryCountFormat[];
extern u8                        D_801C90ED[];
extern u8                        D_801CAF13;
extern u8                        D_801CD78E[];
extern u32                       D_801EB082;
extern BattleStatDisplayTemplate D_801EBEF0;
/* Battler base halfwords, one u16 per 0x118-byte enemy record. */
extern u8                        D_801EBEFA; /* Nine-slot affinity mirror in the high battle block. */
extern u8                        D_801EBEFB;
extern u8                        D_801EBEFC;
extern u8                        D_801EBEFD;
extern u8                        D_801EBEFE;
extern u8                        D_801EBEFF;
extern u8                        D_801EBF00;
extern u8                        D_801EBF01;
extern u8                        D_801EBF02;
/* The status words paired with the alternate local work entries (stride 0x140). */
extern volatile s16              D_801EC2EE;
extern volatile u16              D_801EC2F2;
extern volatile u16              D_801EC30C;
extern volatile u16              D_801EC310;
extern volatile u16              D_801EC312;
extern BattleTemplateStats       g_BattleTemplateStats[]; /* 0x801EC364 */

/* The battle program's handler tables call these functions. */
void        Battle_UpdateDamageDelay(void);
void        Battle_UpdateMemberActEffect(void);
void        Battle_RunAbilityCommandMode(void);
void        Battle_AddMessageAndStep(void);
void        Battle_SetCommandType(void);
void        Battle_ChooseAbility(void);
void        Battle_RouteAbilityTarget(void);
void        Battle_RunAbilityCommandSubstate(void);
void        Battle_SetCommandId(void);
void        Battle_SelectAbilityEnemyTarget(void);
void        Battle_SelectAbilityPartyTarget(void);
void        Battle_ResetSelectionLatch(void);
void        Battle_SetPhaseStep(void);
void        Battle_RunExamineCommandMode(void);
void        Battle_SetAbilityTargetSide(void);
void        Battle_ToggleAbilityTargetSide(void);
void        Battle_OpenChoicePanel(void);
void        Battle_StartExamineTarget(void);
void        Battle_SelectExamineEnemyTarget(void);
void        Battle_ConfirmExamine(void);
void        Battle_CancelExamine(void);
void        Battle_RunItemCommandMode(void);
void        Battle_AddMessageAndStep_800983C4(void);
void        Battle_StartItemCommand(void);
void        Battle_SelectItem(void);
void        Battle_RouteItemTarget(void);
void        Battle_RunItemTargetMode(void);
void        Battle_StartItemTarget(void);
void        Battle_SelectItemEnemyTarget(void);
void        Battle_SelectItemPartyTarget(void);
void        Battle_ConfirmItem(void);
void        Battle_CancelItem(void);
void        Battle_RunItemTargetSideMode(void);
void        Battle_SetItemTargetSide(void);
void        Battle_ToggleItemTargetSide(void);
void        Battle_RunEquipChoiceMode(void);
void        Battle_ChooseEquipAction(void);
void        Battle_SelectEquipSlot(void);
void        Battle_SelectEquipChoice(void);
void        Battle_SelectEquipItem(void);
void        Battle_RouteEquipItem(void);
void        Battle_RunEquipItemMode(void);
void        Battle_SetEquipTarget(void);
void        func_8009A0A4(void);
void        func_8009A254(void);
void        Battle_ConfirmEquipItem(void);
void        Battle_CancelEquipItem(void);
void        Battle_RunEquipCommandMode(void);
void        Battle_InitItemPanel(void);
void        Battle_ClearMenuPanels(void);
void        Battle_TryEscape(void);
void        func_8009B44C(void);
void        Battle_StartEscapeScroll(void);
void        Battle_ScrollEscapeOut(void);
void        Battle_ScrollEscapeBack(void);
void        Battle_FailEscape(void);
void        func_8009B964(void);
void        func_8009CF80(u8* record, s32 index, s32 new_value);
void        Battle_MergeEnemyPanels(void);
void        Battle_DealNoDamage(void);
void        func_8009DAB4(void);
void        Battle_CastThunderStrike(void);
void        Battle_CastBoneDart(void);
void        Battle_CurePoison(void);
void        Battle_CastWhelpBreath(void);
extern void Battle_ApplyHeal(void);
void        Battle_Heal20HP(void);
void        Battle_Heal40HP(void);
void        Battle_Heal100HP(void);
void        Battle_HealFullHP(void);
void        Battle_CureStatusChance(void);
void        Battle_CurePoison_8009DFBC(void);
void        Battle_CureBlindness(void);
void        Battle_CurePetrification(void);
void        Battle_CureAilments(void);
void        Battle_ReviveOneHP(void);
void        Battle_CastChlorine(void);
void        func_8009E1E0(void);
void        Battle_Heal20AP(void);
void        Battle_Heal100AP(void);
void        Battle_DrainHP(void);
extern void Battle_DrainAP(void);
void        func_8009E7C4(void);
void        func_8009E7E4(void);
void        Battle_InflictSleep(void);
void        Battle_InflictConfusion(void);
void        Battle_ReviveQuarterHP(void);
void        Battle_ReviveFullHP(void);
void        Battle_CastBlind(void);
void        Battle_DealHalfWeaponDamage(void);
void        Battle_CastSnap(void);
void        Battle_CastAirRaid(void);
void        func_8009EC48(void);
void        Battle_CastCharge(void);
void        Battle_CastChill(void);
void        func_8009EF08(void);
void        func_8009EF28(void);
void        Battle_DealActionElementDamage(void);
void        Battle_CastMindSword(void);
void        Battle_CastFlyingKick(void);
void        Battle_CastAura(void);
void        Battle_InflictSilence(void);
void        Battle_CastQuake(void);
void        Battle_CastTyphoon(void);
void        Battle_CastLightning(void);
void        Battle_HalveDamage(void);
void        Battle_CastMight(void);
void        Battle_CastInferno(void);
void        Battle_CastBlizzard(void);
void        Battle_CastSirocco(void);
void        Battle_CastFlare(void);
void        Battle_CastProtect(void);
void        Battle_CastWeaken(void);
void        Battle_CastFireblast(void);
void        Battle_CastCyclone(void);
void        Battle_CastSilence(void);
void        Battle_CastJolt(void);
void        Battle_CastHeal(void);
void        Battle_CastSimoon(void);
void        Battle_CastBarrier(void);
void        Battle_CastBonebreak(void);
void        Battle_DealQuarterWeaponDamage(void);
void        Battle_ThirdHPDamage(void);
void        Battle_FullHPDamage(void);
void        Battle_HalfHPDamage(void);
void        Battle_InflictParalysis(void);
void        Battle_CastFrostStrike(void);
void        Battle_InflictBlindness(void);
void        Battle_InflictPoison(void);
void        Battle_CastHowling(void);
void        Battle_CastRest(void);
void        func_8009FA20(void);
void        Battle_CastInfluence(void);
void        Battle_CastWeretiger(void);
void        Battle_CastSnooze(void);
void        Battle_Heal1HP(void);
void        Battle_Heal80HP(void);
void        Battle_Heal240HP(void);
void        Battle_Heal5AP(void);
void        Battle_Heal40AP(void);
void        Battle_UseAngler(void);
void        Battle_CastMyollnir(void);
void        Battle_FullRestore(void);
void        Battle_Heal5HP(void);
void        Battle_DoNothing(void);
void        Battle_CastCharm(void);
void        Battle_CastBackhand(void);
void        Battle_CastTsunami(void);
void        Battle_CastOvum(void);
extern void func_800A0378(void);
void        Battle_CastJump(void);
void        Battle_CastDouse(void);
void        Battle_CastTarget(void);
void        Battle_DoubleRewards(void);
void        Battle_CastIntimidate(void);
void        Battle_StopTurns(void);
void        Battle_CastWardOfLight(void);
void        Battle_CastTimedBlow(void);
void        Battle_CastSacrifice(void);
void        Battle_CastCure(void);
void        Battle_CastTransfer(void);
void        func_800A0C68(void);
void        func_800A0D64(void);
void        Battle_CastBoneDance(void);
void        Battle_CastDisembowel(void);
void        Battle_GrantReprisal(void);
void        Battle_CastFocus(void);
void        Battle_CastMeditation(void);
void        Battle_GrantAlwaysHits(void);
void        Battle_CastSanctuary(void);
void        Battle_CastTornado(void);
void        Battle_GrantDamageImmunity(void);
void        Battle_CastDepress(void);
void        Battle_CastKyrie(void);
void        func_800A1BE4(void);
void        Battle_CastMonopolize(void);
void        Battle_UseMandrake(void);
void        Battle_CastLastResort(void);
void        Battle_CastGloom(void);
void        Battle_CastBerserk(void);
void        Battle_CastVenom(void);
void        Battle_CastDeath(void);
void        Battle_ApplyAbilityDamage(void);
void        Battle_CastDragonBreath(void);
void        func_800A250C(void);
void        Battle_LeechPowerDrain(void);
void        Battle_CastDemonbane(void);
void        Battle_CastParalyzer(void);
void        func_800A26F0(void);
s16         Battle_RollActionDamage(u8 unused, u8 battler_index, u16 base_value, u8 element_flag);
s32         Battle_CalcHeal(u8 unused, u8 battler_index);
void        Battle_AddStatus(u8 battler_index, u16 status_mask);
u16         Battle_CureStatus(u8 battler_index, u16 status_mask);
extern void Battle_AddStatClamped(s16 delta, u8 battler_index);
u8          Battle_PickAbility(u8 battler_index, u8 selection_type);
u8          Battle_RollKyrieHit(u8 battler_index, u8 selection_type);
void        Battle_MarkDamageApplied(void);
u8          Battle_ApplyStatChange(u8 battler_index);
u8          Battle_InflictStatus(s32 status_mask);
u8          Battle_TryAddStatus(s32 status_mask);
s16         Battle_RollHPDamage(s32 divisor);
void        Battle_RunGeneLoad(void);
void        Battle_LoadDraArchive(void);
void        Battle_EndDraLoad(void);
void        Battle_OpenMenu(void);
void        Battle_RunGeneChoice(void);
void        Battle_GeneChoicePick(void);
void        Battle_GeneChoiceEnter(void);
void        Battle_GeneChoiceClose(void);
void        Battle_LoadRe2Archive(void);
void        Battle_EndRe2Load(void);
void        Battle_RunGeneLeftList(void);
void        Battle_GeneLeftListBegin(void);
void        Battle_GeneLeftListOpen(void);
void        Battle_GeneLeftListPick(void);
void        Battle_GeneLeftListOpenConfirm(void);
void        Battle_GeneLeftListReturn(void);
void        Battle_GeneLeftListApply(void);
void        Battle_GeneLeftListQuit(void);
void        Battle_RunGeneGrid(void);
void        Battle_GeneGridBegin(void);
void        Battle_GeneGridPick(void);
void        Battle_GeneGridQuit(void);
void        Battle_GeneGridEnd(void);
void        Battle_RunGeneRightList(void);
void        Battle_GeneRightListBegin(void);
void        Battle_GeneRightListOpen(void);
void        Battle_GeneRightListPick(void);
void        Battle_GeneRightListOpenConfirm(void);
void        Battle_GeneRightListReturn(void);
void        Battle_GeneRightListApply(void);
void        Battle_GeneRightListQuit(void);
void        Battle_RunGeneStep6(void);
void        Battle_JumpAttackTakeOff(void);
void        Battle_JumpAttackWaitTakeOff(void);
void        Battle_JumpAttackAscend(void);
void        Battle_JumpAttackStrike(void);
void        Battle_JumpAttackReturnStart(void);
void        Battle_JumpAttackReturnArc(void);
void        Battle_JumpAttackEnd(void);
void        func_800A8CC8(void);
void        func_800A8D3C(void);
/* Battle_PickRandomTarget at its battle/15 address: the shared name resolves to both images' copies. */
u8          func_800AB760(u8 excluded_slot);
extern void Battle_LoadScriptedEncounter(void);
extern void Battle_InitEnemies(void);
extern void Battle_LoadEncounterEnemies(void);
void        Battle_SetEnemyPanelOffset(s32 enemy_slot, s32 enemy_id);
void        Battle_GeneIconStart(void);
void        Battle_GeneIconRun(void);
void        Battle_EndEffect(void);
void        func_800AD71C(void);
void        func_800AD808(void);
void        Battle_EndEffect_800AD9AC(void);
void        func_800ADA4C(void);
void        func_800ADB74(void);
void        Battle_EndEffect_800ADCA4(void);
void        Battle_CommandGridIconStart(void);
void        Battle_CommandGridIconUpdate(void);
void        Battle_EndEffect_800ADF9C(void);
void        func_800AE9C4(u8 texture_index);
void        Battle_RunAPPanelStep(void);
void        Battle_APPanelOpen(void);
void        Battle_APPanelSlideIn(void);
void        Battle_APPanelSlideOut(void);
void        Battle_RunChoiceBoxesStep(void);
void        Battle_ChoiceBoxesOpen(void);
void        Battle_ChoiceBoxesSlideIn(void);
void        Battle_ChoiceBoxesSlideOut(void);
void        Battle_RunGeneListStep(void);
void        Battle_GeneListOpen(void);
void        Battle_GeneListSlideIn(void);
void        Battle_GeneListSlideOut(void);
void        Battle_GeneListSlideLeft(void);
void        Battle_GeneListSlideRight(void);
void        Battle_RunCommandListStep(void);
void        Battle_CommandListOpen(void);
void        Battle_CommandListSlideIn(void);
void        Battle_CommandListSlideOut(void);
void        Battle_RunCommandGridStep(void);
void        Battle_CommandGridOpen(void);
void        Battle_CommandGridSlideIn(void);
void        Battle_CommandGridSlideOut(void);
void        Battle_DoNothing_800B20CC(void);
void        Battle_DrawInventoryPanel(void);
void        Battle_PanelSlideLeft(void);
void        Battle_InventoryPanelSlideRight(void);
void        Battle_InventoryPanelSlideSettle(void);
void        Battle_RunAbilityListPanel(void);
void        Battle_AbilityListPanelSlideIn(void);
void        Battle_RunEquipComparePanel(void);
void        Battle_EquipComparePanelSlideIn(void);
void        Battle_RunEquipChoicePanel(void);
void        Battle_RunUseEquipPanel(void);
void        UI_ListDrawAbilityRow(s32 x, s32 y, u8 shade, u8 element, u8* name, u8 cost, u8 flags);
u8          Battle_TargetNext(s32 start_slot);
s32         Battle_WrapTargetIndex(s32 low_bound, s32 high_bound, s32 current);
void        func_801DD978(void);
/* The panel scale helper lives in battle/battle/03 (src/overlays/battle/battle/03/
 * Battle_ScaleStat.c). Its retail body multiplies $a0 by $a1 and reads no other
 * argument, and every call site in this target passes two words, so the
 * helper takes two parameters. */
/* Multiplies a permanent stat by its dragon form percentage. */
s16         func_801DE0F8(s32 base, s32 percent);
/* Multiplies its inputs and divides by 100. */
s16         Battle_ScaleRate(s32 base, s32 percent);
void        Battle_AddMessage(u32 index, u32 record_type, u8* text);
/* PsyQ SDK primitive setup helpers called by this target.
 * SetSprt8 / SetSemiTrans are declared by <libgpu.h> (via common.h);
 * GFX_AddPrim is a game primitive-append helper declared by gfx/prim.h. */
void        Battle_ShowMessage(void* message_slot);
s32         func_801DEE4C();
#if defined(MATCHING)
/* A second name for Script_Select that also passes the payload the retail call leaves in $a1. */
void Actor_SelectScript_keep_a1(u32 selector, u32 payload);
#else
#define Actor_SelectScript_keep_a1(selector, payload) Script_Select(selector)
#endif
extern void Battle_ApplyEnemyEvent(EnemyBattler* work_arg, BattleEventPacket* event);
extern u8   Battle_RollElementHit(u8 battler_index, u8 selection_type, u16 input_mask);
extern u32  Battle_IsEnemyDefeated(u32 bit_index);
u8          Battle_RestoreItem(u32 counter_index, u32 packed_value);
extern u8   g_BattleUIStep_nv;
extern u8   D_80145F20[];

/* Store half the calculated damage and queue its animation. */
static inline void Battle_ApplyHalfDamageAnim(s32 anim) {
    s32 half;

    half                              = Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON) / 2;
    g_Battle.target_record->hp_change = half;
    if (half != 0) {
        Battle_TryAddStatus(anim);
    }
}

/* Fill the 3x3 slot grid from the queued-slot allocator, then raise the panel.
 * The trailing values differ per member, so each member writes them; the loop
 * is the shared helper. */
static inline void Battle_FillEffectGrid(s32 type) {
    s32 offset;
    s32 slot;
    s32 row;

    for (row = 0; (u32)(row & BYTE_MASK) < 3U; row++) {
        for (slot = 0; (u32)(slot & BYTE_MASK) < 3U; slot++) {
            offset                          = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, type) & BYTE_MASK;
            g_BattleEffects[offset].timer   = slot;
            g_BattleEffects[offset].arg.row = row;
        }
    }
}

/* Report whether the status byte at offset differs from the masked compare
 * value, for the first three battlers. */
static inline s32 Battle_CompareStatusByte(s32 battler_index, s32 compare_value, s32 offset) {
    volatile u8* entry;
    s32          result;

    result = 1;
    if ((u32)(battler_index & BYTE_MASK) < 3U) {
        entry  = (u8*)(g_Game.current);
        result = (*(entry + offset)) != (compare_value & BYTE_MASK);
    }
    return result;
}

/* Reset the three selection bytes once the lock at -0x7A8D is clear, then run
 * the selection update. */
static inline void Battle_ResetSelectionState(void) {
    volatile u8* battle_selection_state;
    volatile u8* battle_selection_lock;

    battle_selection_state = (u8*)(PARTY_STATE_PTR);
    battle_selection_lock  = BATTLE_LOCK_RAM_BASE;
    if (battle_selection_lock[-0x7A8D] != 0u) {
        return;
    }

    battle_selection_state[0x62E1u] = 1u;
    battle_selection_state[0x62E2u] = 0u;
    battle_selection_state[0x62E3u] = 0u;
    Battle_ClearMenuPanels();
}

/* Roll a hit against the seeded threshold and the caller's rate table.
 *
 * NOTE: the halves are read through a plain (non-volatile) MEM view: a volatile
 * u16 load widened to the signed /5 dividend emits a redundant `andi 0xFFFF`
 * zero-extend the original bytes do not have.
 */
static inline u8 Battle_RollHitForSelection(u8 selection_type, s16 (*hit_rate)(s32, s32)) {
    s32 rate;
    s32 threshold;
    s32 roll_seed;
    s16 temp;
    u8  ret;

    roll_seed = *(u16*)&D_801EC312;
    threshold = (roll_seed / 5) + BATTLE_HIT_THRESHOLD_BASE;
    if (threshold >= BATTLE_HIT_THRESHOLD_MAX + 1) {
        threshold = BATTLE_HIT_THRESHOLD_MAX;
    }
    rate = *(u16*)&D_801EC2F2;
    rate = BATTLE_HIT_RATE_BASE - (rate / 5);
    CLAMP_MIN(rate, BATTLE_HIT_RATE_MIN);
    temp = hit_rate((s32)(selection_type & BYTE_MASK), (s32)(D_801CA71C[g_Battle.action_id].mask & ELEM_ALL));
    if (temp == -1) {
        ret = 0;
    } else {
        ret = (RANDOM_PERCENT()) >= ((threshold * rate * temp) / 10000);
    }
    return ret;
}

/* Write the selected battler's action result from the selection value that the
 * mode selects, clamped at zero. */
static inline void Battle_SelectionDelta(s32 mode) {
    /* FAKE: retail keeps the cell address in $s0 across both selection calls;
     * without the pin GCC rematerialises it after each call and the function
     * measured 0xC short. */
    FAKE_PIN_REG(BattleTargetSelection*, ctx, "s0");
    BattleTurn* result;
    u16         value;

    ctx = (BattleTargetSelection*)&g_Battle.target;
    if (ctx->sel < 3u) {
        value                                                        = Battle_RollHPDamage(mode);
        (*(volatile BattleTurn**)&g_Battle.target_record)->hp_change = (s16)(value - g_Game.members[ctx->sel].chr.stats.defense);
    } else {
        value                                                        = Battle_RollHPDamage(mode);
        (*(volatile BattleTurn**)&g_Battle.target_record)->hp_change = (s16)(value - ENEMY_COMBATANT(ctx->sel).stats.defense);
    }

    result = g_Battle.target_record;
    CLAMP_MIN(result->hp_change, 0);
}

/* Set the selection flag on the chosen battler or mark the pending record,
 * then run the panel update. */
static inline void Battle_SetSelectionFlag(u32 flag) {
    u32         mode;
    BattleTurn* record;
    u8          one;

    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        mode = g_Battle.target;
        if (mode < 3u) {
            g_Game.members[mode].u.turn.action_flags.value |= flag;
        } else {
            ENEMY_COMBATANT(mode).turn.action_flags.value |= flag;
        }
        Battle_RescaleStats(g_Battle.target);
    } else {
        record               = *(BattleTurn**)&g_Battle.target_record;
        /* FAKE: volatile-drop cell read keeps the constant load ahead of
         * the pointer load, so the branch delay slot takes it. */
        one                  = 1;
        record->target_flags = one;
        Battle_QueueAction(0, g_Battle.target);
    }
    Battle_MarkDamageApplied();
}

/* Run the handler quad at offset with the spad step. */
static inline void BattleRunHandlerQuad(s32 offset) {
    ModeHandlers4 handlers;
    PartyMember*  work;

    handlers = *(ModeHandlers4*)((Callback*)&g_BattleCommandGridIconStepHandlers + offset);
    handlers.modes[SELF(PartyMember)->header.mode]();
    work = SELF(PartyMember);
    if ((work->header.flags != 0u) && (work->header.mode != 0u)) {
        func_800AE9C4(work->pick.battler);
    }
}

/* Seed the panel task after the queued slot grid is filled. */
static inline void Battle_SeedQueuedSlotPanel(u8 unk14, u8 unk08) {
    g_UIPanelCurrent->u.addr.unk_14 = unk14;
    g_UIPanelCurrent->v.gauge.w     = unk08;
    g_UIPanelCurrent->v.gauge.h     = 0x11;
    g_UIPanelCurrent->state         = (u8)(g_UIPanelCurrent->state + 1);
}

u8 Battle_AddAbilityStat(u8 battler_index);

u8 Battle_CanTarget(s32 selector, u32 battler_index);

void Battle_MoveRangeToward(BattleRange* target, s32 step);

void Battle_InitEnemy(u8 enemy_slot, u16 enemy_index, s32 x, s32 y);

void Battle_SetSlotEvent(u32 slot, u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload);
/* Add the queued text message and advance the battle UI state. The member declares temp. */
#define BATTLE_ADD_MESSAGE_AND_STEP() \
    temp = UI_MessageGetText(0x4000); \
    Battle_AddMessage(2, 0xFF, temp); \
    g_Battle.ui_mode += 1;

#endif
