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
 * are the g_Self stores in func_800ADD44 (retail asm byte/half/word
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

extern StepHandlers3         D_80096994;
extern StepHandlers3         D_800969A0;
extern StepHandlers3         D_800969AC;
/* D_800969B8 */
extern StepHandlers3         g_BattleCommandGridIconStepRoutines;
/* D_800969E4 */
extern ModeHandlers5         g_BattleChoicePanelModeRoutines;
/* D_800969F8 */
extern StepHandlers3         g_BattleApPanelStepRoutines;
extern volatile u8           D_80096A04[4];
/* D_80096A08 */
extern StepHandlers3         g_BattleChoiceBoxesStepRoutines;
/* D_80096A14 */
extern StepHandlers5         g_BattleGeneListStepRoutines;
/* Main-executable battle state consumed by target-local lifts. */
extern char                  D_80096A28[];
extern char                  D_80096A2C[];
/* D_80096A34 */
extern StepHandlers3         g_BattleCommandListStepRoutines;
/* D_80096A40 */
extern StepHandlers3         g_BattleCommandGridStepRoutines;
extern char                  D_80096A54[];
extern Callback              func_800B43B8[];
/* D_800B43D4 */
extern Callback              g_BattleAbilityCommandStepRoutines[17];
extern Callback              g_BattleExamineStepRoutines[4];
/* D_800B4428 */
extern Callback              g_BattleItemCommandStepRoutines[12];
/* D_800B4458 */
extern Callback              g_BattleItemTargetModeRoutines[5];
/* D_800B446C */
extern Callback              g_BattleItemTargetSideModeRoutines[4];
/* D_800B447C */
extern Callback              g_BattleEquipChoiceModeRoutines[4];
/* D_800B448C */
extern Callback              g_BattleEquipItemModeRoutines[5];
extern Callback              D_800B44A0[];
extern u8                    D_800B44B0[];
extern u8                    D_800B44B8[];
/* D_800B44C8 */
extern Callback              g_BattleEscapeCommandStepRoutines[3];
extern Callback              D_800B44D4[4];
extern Callback              D_800B44E4[];
/* D_800B45E0 */
extern u8                    g_BattleItemEffectIds[96];
/* D_800B4640 */
extern u8                    g_BattleWeaponEffectIds[92];
/* D_800B469C */
extern u8                    g_BattleArmorEffectIds[72];
/* D_800B46E4 */
extern u8                    g_BattleAccessoryEffectIds[40];
extern u8*                   D_800B470C[4];
/* D_800B471C */
extern Callback              g_BattleItemEffects[130];
extern u8                    g_BattleEscapeThresholds[];
extern u8                    g_BattleAbilityEffectIds[];
extern s8                    D_800B4924[];
extern u16                   D_800B492C[16];
/* Overlay data and routines the sources use; names are the retail addresses. */
extern s16                   D_800B494C[8];
extern s16                   D_800B495C[8];
extern s16                   D_800B496C[8];
extern s16                   D_800B497C[8];
extern s16                   D_800B498C[400];
extern u8                    D_800B4C90[];
/* D_800B4CAC */
extern Callback              g_BattleGeneStepRoutines[7];
/* D_800B4CC8 */
extern Callback              g_BattleGeneLoadStepRoutines[2];
/* D_800B4CD0 */
extern Callback              g_BattleGeneChoiceStepRoutines[5];
/* D_800B4CE4 */
extern Callback              g_BattleGeneLeftListStepRoutines[7];
/* D_800B4D00 */
extern Callback              g_BattleGeneGridStepRoutines[5];
/* D_800B4D14 */
extern Callback              g_BattleGeneRightListStepRoutines[7];
/* D_800B4D30 */
extern Callback              g_BattleGeneStep6Routines[];
extern u8                    D_800B4D7C[18][14];
extern u8                    D_800B4E78[5][5];
/* D_800B4E94 */
extern u8                    s_BattleAffinityLevelBonus[5];
extern u8                    D_800B4E99[5];
extern u8                    D_800B4E9E[5];
extern u8                    D_800B4EE0[21][14];
extern u8                    D_800B5008[21][8];
extern u16                   D_800B51E8[4][2];
extern u8                    D_800B70AC[];
extern PartyMember           s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT];
/* D_800B50B0 */
extern Callback              g_BattleJumpAttackStepRoutines[7];
extern Callback              D_800B50CC[2];
/* D_800B50D4 */
extern Callback              g_BattleUpdateAfterimageRoutines[];
extern u8                    D_800B50DC[];
extern u8                    D_800B50E4[];
extern u16                   D_800B50EC[][7];
/* D_800B5108 */
extern Callback              g_BattleLoadScriptedEncounterRoutines[];
/* D_800B65F8 */
extern BattleSelection       g_BattleSelections[];
extern BattleSelectionAction D_800B65FC[];
extern u8                    D_800B6BF0[4];
extern Callback              D_800B6BF4[];
/* D_800B6C04 */
extern u8                    g_BattlePanelUV[];
/* D_800B6C28 */
extern u8                    s_BattleCellRowCount[8];
/* D_800B6C30 */
extern u8                    s_BattleCellRowDivisor[8];
/* D_800B6C38 */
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
extern volatile u16          g_BattleChoiceLabels[28];
/* The two glyph runs UI_SpriteDrawRun stamps at the frame's top-left corner;
 * they lie inside the g_BattleChoiceLabels word table, so their length is unproven. */
extern u8                    D_800B6D44[];
extern u8                    D_800B6D50[];
/* D_800B6D5C */
extern u8                    s_BattleFrameTitles[2][5];
/* D_800B6D68 */
extern u8                    s_BattleAbilityIcon[25];
/* D_800B6D84 */
extern u8                    s_BattleAbilityLine1Run[12];
/* D_800B6D90 */
extern u8                    s_BattleAbilityLine2Run[12];
/* D_800B6D9C */
extern u8                    s_BattleAbilityLine1FlagRun[12];
/* D_800B6DA8 */
extern u8                    s_BattleAbilityLine2FlagRun[12];
/* The panel slots' palette and sprite blocks; Battle_DrawUseEquipBoxes hands their
 * addresses to func_8014F800 and UI_SpriteDrawRun. */
/* D_800B6DCC */
extern u8                    s_BattlePanelSelectedMarker[6];
/* D_800B6DD4 */
extern u8                    s_BattlePanelUnselectedMarker[6];
/* D_800B6DDC */
extern u8                    s_BattlePanelValueRun[42];
/* D_800B6E08 */
extern Callback              g_BattlePanelModeRoutines[6];
/* D_800B6E20 */
extern Callback              g_BattleInventoryPanelStepRoutines[5];
/* D_800B6E34 */
extern Callback              g_BattleAbilityListPanelStepRoutines[3];
/* D_800B6E40 */
extern Callback              g_BattleEquipComparePanelStepRoutines[4];
/* D_800B6E50 */
extern Callback              g_BattleEquipChoicePanelRoutines[];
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
/* D_800B6F3C */
extern char                              s_BattlePanelUseLabel[4];
/* D_800B6F40 */
extern char                              s_BattlePanelEquipLabel[5];
/* D_800B6F50 */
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
/* D_80145500 */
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
/* D_801463D8 */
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
/* D_801EC364 */
extern BattleTemplateStats       g_BattleTemplateStats[]; /* 0x801EC364 */

/* The battle program's handler tables call these functions. */
/* func_80096F3C */
void        Battle_RunAbilityCommandMode(void);
/* func_80096F78 */
void        Battle_AddMessageAndStep(void);
void        Battle_SetCommandType(void);
void        Battle_ChooseAbility(void);
/* func_8009761C */
void        Battle_RouteAbilityTarget(void);
/* func_8009773C */
void        Battle_RunAbilityCommandSubstate(void);
void        Battle_SetCommandId(void);
/* func_80097844 */
void        Battle_SelectAbilityEnemyTarget(void);
/* func_800979E4 */
void        Battle_SelectAbilityPartyTarget(void);
void        Battle_ResetSelectionLatch(void);
void        Battle_SetPhaseStep(void);
/* func_80097D1C */
void        Battle_RunExamineCommandMode(void);
/* func_80097D58 */
void        Battle_SetAbilityTargetSide(void);
/* func_80097DC0 */
void        Battle_ToggleAbilityTargetSide(void);
/* func_80097FE8 */
void        Battle_OpenChoicePanel(void);
/* func_800980E4 */
void        Battle_StartExamineTarget(void);
/* func_80098144 */
void        Battle_SelectExamineEnemyTarget(void);
/* func_80098254 */
void        Battle_ConfirmExamine(void);
/* func_800982E4 */
void        Battle_CancelExamine(void);
/* func_80098388 */
void        Battle_RunItemCommandMode(void);
/* func_800983C4 */
void        Battle_AddMessageAndStep_800983C4(void);
/* func_80098408 */
void        Battle_StartItemCommand(void);
/* func_80098450 */
void        Battle_SelectItem(void);
/* func_800989FC */
void        Battle_RouteItemTarget(void);
/* func_80098B08 */
void        Battle_RunItemTargetMode(void);
/* func_80098B44 */
void        Battle_StartItemTarget(void);
/* func_80098C18 */
void        Battle_SelectItemEnemyTarget(void);
/* func_80098DC4 */
void        Battle_SelectItemPartyTarget(void);
/* func_80098FD4 */
void        Battle_ConfirmItem(void);
/* func_80099114 */
void        Battle_CancelItem(void);
/* func_80099178 */
void        Battle_RunItemTargetSideMode(void);
/* func_800991B4 */
void        Battle_SetItemTargetSide(void);
/* func_80099248 */
void        Battle_ToggleItemTargetSide(void);
/* func_80099328 */
void        Battle_RunEquipChoiceMode(void);
/* func_80099364 */
void        Battle_ChooseEquipAction(void);
/* func_80099568 */
void        Battle_SelectEquipSlot(void);
/* func_80099830 */
void        Battle_SelectEquipChoice(void);
/* func_80099B74 */
void        Battle_SelectEquipItem(void);
/* func_80099E80 */
void        Battle_RouteEquipItem(void);
/* func_80099F90 */
void        Battle_RunEquipItemMode(void);
/* func_80099FCC */
void        Battle_SetEquipTarget(void);
void        func_8009A0A4(void);
void        func_8009A254(void);
/* func_8009A468 */
void        Battle_ConfirmEquipItem(void);
/* func_8009A518 */
void        Battle_CancelEquipItem(void);
/* func_8009A590 */
void        Battle_RunEquipCommandMode(void);
/* func_8009AF84 */
void        Battle_InitItemPanel(void);
/* func_8009B20C */
void        Battle_ClearMenuPanels(void);
/* func_8009B2B0 */
void        Battle_TryEscape(void);
void        func_8009B44C(void);
/* func_8009B488 */
void        Battle_StartEscapeScroll(void);
/* func_8009B700 */
void        Battle_ScrollEscapeOut(void);
/* func_8009B794 */
void        Battle_ScrollEscapeBack(void);
/* func_8009B828 */
void        Battle_FailEscape(void);
void        func_8009B964(void);
/* func_8009BACC */
u8          Battle_CalcEscapeChance(s32 diff);
u8          func_8009C794(s32 skip_slot, s32 enemy_slot);
/* func_8009C8AC */
u8          Battle_ActionHasElement(u16 required_mask);
/* func_8009CCBC */
void        Battle_ScaleEnemyStat(EnemyBattler* battler, s32 rate_type, s32 rate_percent);
void        func_8009CF80(u8* record, s32 index, s32 new_value);
/* func_8009CFEC */
void        Battle_MergeEnemyPanels(void);
/* func_8009DA94 */
void        Battle_DealNoDamage(void);
void        func_8009DAB4(void);
/* func_8009DBA4 */
void        Battle_CastThunderStrike(void);
/* func_8009DC6C */
void        Battle_CastBoneDart(void);
/* func_8009DD20 */
void        Battle_CurePoison(void);
/* func_8009DD50 */
void        Battle_CastWhelpBreath(void);
/* func_8009DE18 */
extern void Battle_ApplyHeal(void);
/* func_8009DE50 */
void        Battle_Heal20HP(void);
/* func_8009DE64 */
void        Battle_Heal40HP(void);
/* func_8009DE78 */
void        Battle_Heal100HP(void);
/* func_8009DE8C */
void        Battle_HealFullHP(void);
/* func_8009DF70 */
void        Battle_CureStatusChance(void);
/* func_8009DFBC */
void        Battle_CurePoison_8009DFBC(void);
/* func_8009DFEC */
void        Battle_CureBlindness(void);
/* func_8009E01C */
void        Battle_CurePetrification(void);
/* func_8009E04C */
void        Battle_CureAilments(void);
/* func_8009E07C */
void        Battle_ReviveOneHP(void);
/* func_8009E184 */
void        Battle_CastChlorine(void);
void        func_8009E1E0(void);
/* func_8009E200 */
void        Battle_Heal20AP(void);
/* func_8009E224 */
void        Battle_Heal100AP(void);
/* func_8009E248 */
void        Battle_DrainHP(void);
/* func_8009E500 */
extern void Battle_DrainAP(void);
void        func_8009E7C4(void);
void        func_8009E7E4(void);
/* func_8009E804 */
void        Battle_InflictSleep(void);
/* func_8009E824 */
void        Battle_InflictConfusion(void);
/* func_8009E844 */
void        Battle_ReviveQuarterHP(void);
/* func_8009E98C */
void        Battle_ReviveFullHP(void);
/* func_8009EA30 */
void        Battle_CastBlind(void);
void        func_8009EA8C(void);
/* func_8009EACC */
void        Battle_CastSnap(void);
/* func_8009EB28 */
void        Battle_CastAirRaid(void);
void        func_8009EC48(void);
/* func_8009EDB4 */
void        Battle_CastCharge(void);
/* func_8009EECC */
void        Battle_CastChill(void);
void        func_8009EF08(void);
void        func_8009EF28(void);
void        func_8009EFB8(void);
/* func_8009F010 */
void        Battle_CastMindSword(void);
/* func_8009F0A4 */
void        Battle_CastFlyingKick(void);
/* func_8009F1BC */
void        Battle_CastAura(void);
/* func_8009F258 */
void        Battle_InflictSilence(void);
/* func_8009F278 */
void        Battle_CastQuake(void);
/* func_8009F2B0 */
void        Battle_CastTyphoon(void);
/* func_8009F2E8 */
void        Battle_CastLightning(void);
/* func_8009F320 */
void        Battle_HalveDamage(void);
/* func_8009F3DC */
void        Battle_CastMight(void);
/* func_8009F414 */
void        Battle_CastInferno(void);
/* func_8009F44C */
void        Battle_CastBlizzard(void);
/* func_8009F484 */
void        Battle_CastSirocco(void);
/* func_8009F4BC */
void        Battle_CastFlare(void);
/* func_8009F4F4 */
void        Battle_CastProtect(void);
/* func_8009F52C */
void        Battle_CastWeaken(void);
/* func_8009F564 */
void        Battle_CastFireblast(void);
/* func_8009F59C */
void        Battle_CastCyclone(void);
/* func_8009F5D4 */
void        Battle_CastSilence(void);
/* func_8009F60C */
void        Battle_CastJolt(void);
/* func_8009F644 */
void        Battle_CastHeal(void);
/* func_8009F67C */
void        Battle_CastSimoon(void);
/* func_8009F6B4 */
void        Battle_CastBarrier(void);
/* func_8009F6EC */
void        Battle_CastBonebreak(void);
void        func_8009F758(void);
/* func_8009F7EC */
void        Battle_ThirdHPDamage(void);
/* func_8009F814 */
void        Battle_FullHPDamage(void);
/* func_8009F83C */
void        Battle_HalfHPDamage(void);
/* func_8009F864 */
void        Battle_InflictParalysis(void);
/* func_8009F884 */
void        Battle_CastFrostStrike(void);
/* func_8009F978 */
void        Battle_InflictBlindness(void);
/* func_8009F998 */
void        Battle_InflictPoison(void);
/* func_8009F9B8 */
void        Battle_CastHowling(void);
/* func_8009F9E0 */
void        Battle_CastRest(void);
void        func_8009FA20(void);
/* func_8009FAE4 */
void        Battle_CastInfluence(void);
/* func_8009FB38 */
void        Battle_CastWeretiger(void);
/* func_8009FE10 */
void        Battle_CastSnooze(void);
/* func_8009FE70 */
void        Battle_Heal1HP(void);
/* func_8009FE84 */
void        Battle_Heal80HP(void);
/* func_8009FE98 */
void        Battle_Heal240HP(void);
/* func_8009FEAC */
void        Battle_Heal5AP(void);
void        func_8009FED0(void);
/* func_8009FEF4 */
void        Battle_UseAngler(void);
/* func_8009FF7C */
void        Battle_CastMyollnir(void);
/* func_8009FFB4 */
void        Battle_FullRestore(void);
/* func_8009FFE4 */
void        Battle_Heal5HP(void);
/* func_8009FFF8 */
void        Battle_DoNothing(void);
/* func_800A0000 */
void        Battle_CastCharm(void);
/* func_800A0188 */
void        Battle_CastBackhand(void);
/* func_800A0244 */
void        Battle_CastTsunami(void);
/* func_800A02E8 */
void        Battle_CastOvum(void);
extern void func_800A0378(void);
/* func_800A042C */
void        Battle_CastJump(void);
/* func_800A0564 */
void        Battle_CastDouse(void);
/* func_800A0660 */
void        Battle_CastTarget(void);
/* func_800A07D0 */
void        Battle_DoubleRewards(void);
/* func_800A0898 */
void        Battle_CastIntimidate(void);
/* func_800A0920 */
void        Battle_StopTurns(void);
/* func_800A0A04 */
void        Battle_CastWardOfLight(void);
/* func_800A0A40 */
void        Battle_CastTimedBlow(void);
/* func_800A0B2C */
void        Battle_CastSacrifice(void);
/* func_800A0BF4 */
void        Battle_CastCure(void);
/* func_800A0C44 */
void        Battle_CastTransfer(void);
void        func_800A0C68(void);
void        func_800A0D64(void);
/* func_800A0E68 */
void        Battle_CastBoneDance(void);
/* func_800A0EC4 */
void        Battle_CastDisembowel(void);
void        Battle_GrantReprisal(void);
/* func_800A14B4 */
void        Battle_CastFocus(void);
/* func_800A15DC */
void        Battle_CastMeditation(void);
void        Battle_GrantAlwaysHits(void);
/* func_800A17A4 */
void        Battle_CastSanctuary(void);
/* func_800A1978 */
void        Battle_CastTornado(void);
void        Battle_GrantDamageImmunity(void);
/* func_800A1AD0 */
void        Battle_CastDepress(void);
/* func_800A1B38 */
void        Battle_CastKyrie(void);
void        func_800A1BE4(void);
/* func_800A1CB4 */
void        Battle_CastMonopolize(void);
/* func_800A1D84 */
void        Battle_UseMandrake(void);
/* func_800A2120 */
void        Battle_CastLastResort(void);
/* func_800A21D0 */
void        Battle_CastGloom(void);
/* func_800A22CC */
void        Battle_CastBerserk(void);
/* func_800A23CC */
void        Battle_CastVenom(void);
/* func_800A2404 */
void        Battle_CastDeath(void);
void        Battle_ApplyAbilityDamage(void);
/* func_800A243C */
void        Battle_CastDragonBreath(void);
void        func_800A250C(void);
/* func_800A2560 */
void        Battle_LeechPowerDrain(void);
/* func_800A2598 */
void        Battle_CastDemonbane(void);
/* func_800A2668 */
void        Battle_CastParalyzer(void);
void        func_800A26F0(void);
s16         Battle_RollActionDamage(u8 unused, u8 battler_index, u16 base_value, u8 element_flag);
s16         Battle_GetFireResistance(u8 battler_index, u16 element_mask);
s16         func_800A2EF0(u8 battler_index, u16 element_mask);
/* func_800A30E8 */
s32         Battle_CalcHeal(u8 unused, u8 battler_index);
/* func_800A31E0 */
void        Battle_AddStatus(u8 battler_index, u16 status_mask);
bool        func_800A3638(s32 battler_index, s32 compare_value);
u8          func_800A36BC(s32 battler_index, s32 compare_value);
/* func_800A36F0 */
u16         Battle_CureStatus(u8 battler_index, u16 status_mask);
extern void Battle_AddStatClamped(s16 delta, u8 battler_index);
u8          Battle_PickAbility(u8 battler_index, u8 selection_type);
/* func_800A3C9C */
u8          Battle_RollKyrieHit(u8 battler_index, u8 selection_type);
void        Battle_MarkDamageApplied(void);
/* func_800A403C */
u8          Battle_ApplyStatChange(u8 battler_index);
/* func_800A41D8 */
u8          Battle_InflictStatus(s32 status_mask);
/* func_800A4238 */
u8          Battle_TryAddStatus(s32 status_mask);
/* func_800A4294 */
s16         Battle_RollHPDamage(s32 divisor);
/* func_800A46C4 */
void        Battle_RunGeneLoad(void);
/* func_800A4700 */
void        Battle_LoadDraArchive(void);
/* func_800A4744 */
void        Battle_EndDraLoad(void);
/* func_800A47AC */
void        Battle_OpenMenu(void);
/* func_800A4900 */
void        Battle_RunGeneChoice(void);
/* func_800A493C */
void        Battle_GeneChoicePick(void);
/* func_800A4AD0 */
void        Battle_GeneChoiceEnter(void);
/* func_800A4B08 */
void        Battle_GeneChoiceClose(void);
/* func_800A4B2C */
void        Battle_LoadRe2Archive(void);
/* func_800A4BB4 */
void        Battle_EndRe2Load(void);
/* func_800A4C08 */
void        Battle_RunGeneLeftList(void);
/* func_800A4C44 */
void        Battle_GeneLeftListBegin(void);
/* func_800A4C70 */
void        Battle_GeneLeftListOpen(void);
/* func_800A4D3C */
void        Battle_GeneLeftListPick(void);
/* func_800A50B8 */
void        Battle_GeneLeftListOpenConfirm(void);
/* func_800A5120 */
void        Battle_GeneLeftListReturn(void);
/* func_800A5164 */
void        Battle_GeneLeftListApply(void);
/* func_800A5244 */
void        Battle_GeneLeftListQuit(void);
/* func_800A52C4 */
void        Battle_RunGeneGrid(void);
/* func_800A5300 */
void        Battle_GeneGridBegin(void);
/* func_800A5330 */
void        Battle_GeneGridPick(void);
/* func_800A5874 */
void        Battle_GeneGridQuit(void);
/* func_800A58F4 */
void        Battle_GeneGridEnd(void);
/* func_800A59AC */
void        Battle_RunGeneRightList(void);
/* func_800A59E8 */
void        Battle_GeneRightListBegin(void);
/* func_800A5A18 */
void        Battle_GeneRightListOpen(void);
/* func_800A5AE4 */
void        Battle_GeneRightListPick(void);
/* func_800A5DE0 */
void        Battle_GeneRightListOpenConfirm(void);
/* func_800A5E54 */
void        Battle_GeneRightListReturn(void);
/* func_800A5E98 */
void        Battle_GeneRightListApply(void);
/* func_800A5F80 */
void        Battle_GeneRightListQuit(void);
/* func_800A5FF0 */
void        Battle_RunGeneStep6(void);
bool        func_800A6CF8(u8 selection_id, u8 column_index);
u8          func_800A6D84(void);
void        func_800A6E14(u8 value);
void        func_800A7C14(u8 slot);
extern u8   func_800A805C(void);
/* func_800A82A0 */
extern bool Battle_HasGene(u8 selection_id);
extern void Battle_SetGeneCount(void);
/* func_800A83F8 */
void        Battle_UpdateMemberActEffect(void);
/* func_800A8450 */
void        Battle_EffectActivateMember(void);
/* func_800A84FC */
void        Battle_EffectWaitPending(void);
/* func_800A85A8 */
void        Battle_JumpAttackTakeOff(void);
/* func_800A8610 */
void        Battle_JumpAttackWaitTakeOff(void);
/* func_800A8678 */
void        Battle_JumpAttackAscend(void);
/* func_800A87D4 */
void        Battle_JumpAttackStrike(void);
/* func_800A8A28 */
void        Battle_JumpAttackReturnStart(void);
/* func_800A8B40 */
void        Battle_JumpAttackReturnArc(void);
/* func_800A8BD0 */
void        Battle_JumpAttackEnd(void);
void        func_800A8CC8(void);
void        func_800A8D3C(void);
/* func_800AA874 */
extern u32  Battle_HasLearnedAbility(u32 bit_index);
/* func_800AA8A4 */
bool        Battle_SkillListFull(s32 battler_index);
bool        func_800AB470(u8 battler_index);
bool        func_800AB4BC(s32 type_index);
void        func_800AB570(s32 battler_index);
/* func_800AB68C */
u8          Battle_PickRandomPartySlot(u8 excluded_slot);
/* Battle_PickRandomTarget at its battle/15 address: the shared name resolves to both images' copies. */
u8          func_800AB760(u8 excluded_slot);
/* func_800ABBE0 */
extern void Battle_LoadScriptedEncounter(void);
/* func_800ABC30 */
extern void Battle_InitEnemies(void);
extern void Battle_LoadEncounterEnemies(void);
/* func_800AD0A8 */
void        Battle_SetEnemyPanelOffset(s32 enemy_slot, s32 enemy_id);
void        func_800AD2EC(void);
/* func_800AD434 */
void        Battle_GeneIconRun(void);
/* func_800AD4D4 */
extern void Battle_GeneIconPlace(void);
extern void func_800AD5C8(void);
/* func_800AD67C */
void        Battle_EndEffect(void);
void        func_800AD71C(void);
void        func_800AD808(void);
extern void func_800AD8D8(void);
extern void func_800AD930(void);
/* func_800AD9AC */
void        Battle_EndEffect_800AD9AC(void);
void        func_800ADA4C(void);
void        func_800ADB74(void);
/* func_800ADCA4 */
void        Battle_EndEffect_800ADCA4(void);
void        func_800ADD44(void);
/* func_800ADE6C */
void        Battle_CommandGridIconUpdate(void);
/* func_800ADF9C */
void        Battle_EndEffect_800ADF9C(void);
/* func_800AE06C */
void        Battle_DamageDelayStart(void);
/* func_800AE09C */
void        Battle_DamageDelayWait(void);
void        func_800AE9C4(u8 texture_index);
/* func_800B01F0 */
void        Battle_RunApPanelStep(void);
/* func_800B0250 */
void        Battle_ApPanelOpen(void);
/* func_800B0398 */
void        Battle_ApPanelSlideIn(void);
/* func_800B0410 */
void        Battle_ApPanelSlideOut(void);
/* func_800B0498 */
void        Battle_DrawApPanel(void);
/* func_800B06F4 */
void        Battle_DrawPanelFrame(s16 x, s16 y, u8 width, u8 height);
/* func_800B09CC */
void        Battle_RunChoiceBoxesStep(void);
/* func_800B0A2C */
void        Battle_ChoiceBoxesOpen(void);
/* func_800B0A54 */
void        Battle_ChoiceBoxesSlideIn(void);
/* func_800B0AB0 */
void        Battle_ChoiceBoxesSlideOut(void);
/* func_800B0B0C */
void        Battle_DrawChoiceBoxes(s16 base_x, s16 base_y);
/* func_800B0CE4 */
void        Battle_RunGeneListStep(void);
/* func_800B0D54 */
void        Battle_GeneListOpen(void);
/* func_800B0E24 */
void        Battle_GeneListSlideIn(void);
/* func_800B0E6C */
void        Battle_GeneListSlideOut(void);
/* func_800B0EC4 */
void        Battle_GeneListSlideLeft(void);
/* func_800B0F30 */
void        Battle_GeneListSlideRight(void);
/* func_800B0F9C */
extern void Battle_DrawGeneList(void);
/* func_800B138C */
void        Battle_RunCommandListStep(void);
/* func_800B13EC */
void        Battle_CommandListOpen(void);
/* func_800B14BC */
void        Battle_CommandListSlideIn(void);
/* func_800B1504 */
void        Battle_CommandListSlideOut(void);
/* func_800B155C */
void        Battle_RunCommandGridStep(void);
/* func_800B15BC */
void        Battle_CommandGridOpen(void);
/* func_800B1664 */
void        Battle_CommandGridSlideIn(void);
/* func_800B16D0 */
void        Battle_CommandGridSlideOut(void);
/* func_800B1728 */
extern void Battle_DrawCommandList(void);
/* func_800B1A74 */
extern void Battle_DrawTitledFrame(s16 x, s16 y, s32 unused_a, s32 unused_b, u8 title_index);
/* func_800B20CC */
void        Battle_DoNothing_800B20CC(void);
/* func_800B2104 */
void        Battle_DrawInventoryPanel(void);
/* func_800B2158 */
void        Battle_PanelSlideLeft(void);
/* func_800B2198 */
void        Battle_InventoryPanelSlideRight(void);
/* func_800B21D8 */
void        Battle_InventoryPanelSlideSettle(void);
/* func_800B2258 */
void        Battle_RunAbilityListPanel(void);
/* func_800B22EC */
void        Battle_AbilityListPanelSlideIn(void);
/* func_800B232C */
void        Battle_RunEquipComparePanel(void);
/* func_800B2438 */
void        Battle_EquipComparePanelSlideIn(void);
/* func_800B2478 */
void        Battle_RunEquipChoicePanel(void);
/* func_800B250C */
void        Battle_PanelSlideOutOption_800B250C(void);
/* func_800B258C */
void        Battle_RunUseEquipPanel(void);
/* func_800B25C0 */
void        Menu_DrawInventoryWindow(MenuPanelTask* task);
void        func_800B2C90(MenuPanelTask* task);
/* func_800B3324 */
void        Battle_DrawEquipCompareWindow(u8 index, s32 x, s32 y, s32 patch, u8 hide_changes, MenuPanelTask* task);
/* func_800B3AE8 */
void        Menu_DrawEquipChoiceWindow(MenuPanelTask* task);
/* func_800B4220 */
void        Battle_DrawUseEquipBoxes(s16 x, s16 y, u8 selected);
/* func_801AF494 */
/* func_801AF930 */
void        UI_ListDrawAbilityRow(s32 x, s32 y, u8 shade, u8 element, u8* name, u8 cost, u8 flags);
/* func_801DB5CC */
u8          Battle_TargetNext(s32 start_slot);
/* func_801DB6F4 */
s32         Battle_WrapTargetIndex(s32 low_bound, s32 high_bound, s32 current);
/* func_801DD978 */
void        func_801DD978(void);
/* The panel scale helper lives in battle/battle/03 (src/overlays/battle/battle/03/
 * Battle_ScaleStat.c). Its retail body multiplies $a0 by $a1 and reads no other
 * argument, and every call site in this target passes two words, so the
 * helper takes two parameters. */
/* Multiplies a permanent stat by its dragon form percentage. */
s16         func_801DE0F8(s32 base, s32 percent);
/* Multiplies its inputs and divides by 100. */
s16         Battle_ScaleRate(s32 base, s32 percent);
/* func_801DE8C0 */
void        Battle_AddMessage(u32 index, u32 record_type, u8* text);
/* PsyQ SDK primitive setup helpers called by this target.
 * SetSprt8 / SetSemiTrans are declared by <libgpu.h> (via common.h);
 * GFX_AddPrim is a game primitive-append helper declared by gfx/prim.h. */
/* func_801DE94C */
/* func_801DEA64 */
void        Battle_ShowMessage(void* message_slot);
s32         func_801DEE4C();
#if defined(MATCHING)
/* A second name for Script_Select that also passes the payload the retail call leaves in $a1. */
void Actor_SelectScript_keep_a1(u32 selector, u32 payload);
#else
#define Actor_SelectScript_keep_a1(selector, payload) Script_Select(selector)
#endif
/* func_80097574 */
bool        Battle_IsAbilityLocked(void);
/* func_80097EC0 */
void        Battle_InitAbilityPanel(void);
/* func_8009A744 */
void        Battle_ApplyEquipment(void);
/* func_8009AAE8 */
extern void Battle_PreviewEquipment(void);
/* func_8009B03C */
void        Battle_InitEquipChangePanel(void);
/* func_8009B160 */
void        Battle_InitEquipUsePanel(void);
/* func_8009C994 */
extern void Battle_ApplyEnemyEvent(EnemyBattler* work_arg, BattleEventPacket* event);
extern u8   Battle_EnemyEventTriggered(volatile EnemyBattler* enemy, s32 bit_index);
extern void Battle_SetEnemyEventTriggered(EnemyBattler* enemy, s32 bit, u8 set);
extern u8   func_800A3B6C(u8 battler_index, u8 selection_type, u16 input_mask);
bool        func_800A4FD8(void);
bool        func_800A5D00(void);
u8          func_800A6C2C(void);
s32         Battle_AppendComboIds(u8 combination, u8 count);
/* func_800A9FC4 */
void        Battle_RescalePanel(Character* rec, s32 slot);
/* func_800AA5F4 */
bool        Battle_SlotTargetsActive(s32 slot);
bool        func_800AA7A0(u8 slot);
/* func_800AD044 */
extern u32  Battle_IsEnemyDefeated(u32 bit_index);
/* func_800B1DAC */
extern void Battle_DrawAbilityIcon(s16 x, s16 y, u8 ability_type);
u8          Battle_RestoreItem(u32 counter_index, u32 packed_value);
extern u8   g_BattleUIStep_nv;
extern u8   D_80145F20[];

/* Store half the calculated damage and queue its animation. */
static inline void BattleApplyHalfDamage(s32 anim) {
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
static inline void BattleFillEffectGrid(s32 type) {
    s32 offset;
    s32 slot;
    s32 row;

    for (row = 0; (u32)(row & BYTE_MASK) < 3U; row++) {
        for (slot = 0; (u32)(slot & BYTE_MASK) < 3U; slot++) {
            offset                             = Battle_AllocEffect(0, type) & BYTE_MASK;
            g_BattleEffects[offset].unk_0A     = slot;
            g_BattleEffects[offset].arg.unk_09 = row;
        }
    }
}

/* Report whether the status byte at offset differs from the masked compare
 * value, for the first three battlers. */
static inline s32 BattleCompareStatusByte(s32 battler_index, s32 compare_value, s32 offset) {
    volatile u8* entry;
    s32          result;

    result = 1;
    if ((u32)(battler_index & BYTE_MASK) < 3U) {
        entry  = (u8*)(g_Game.current);
        result = (*(entry + offset)) != (compare_value & BYTE_MASK);
    }
    return result;
}

/* Run the handler the spad step byte selects out of the caller's table. */
static inline void Battle_DispatchEffect(StepHandlers3* table) {
    StepHandlers3 handlers;
    PartyMember*  work;

    handlers  = *table;
    work      = SELF(PartyMember);
    g_Scripts = BATTLE_SCRIPT_TABLE;
    ((Callback*)&handlers)[work->header.mode]();
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* Reset the three selection bytes once the lock at -0x7A8D is clear, then run
 * the selection update. */
static inline void BattleResetSelectionState(void) {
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
static inline u8 BattleRollHitChance(u8 selection_type, s16 (*hit_rate)(s32, s32)) {
    s32 rate;
    s32 threshold;
    s32 rollSeed;
    s16 temp;
    u8  ret;

    rollSeed  = *(u16*)&D_801EC312;
    threshold = (rollSeed / 5) + BATTLE_HIT_THRESHOLD_BASE;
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
static inline void BattleSelectionDelta(s32 mode) {
    /* FAKE: retail keeps the cell address in $s0 across both selection calls;
     * without the pin GCC rematerialises it after each call and the function
     * measured 0xC short. */
    FAKE_REG(BattleTargetSelection*, ctx, "s0");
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
static inline void BattleSetSelectionFlag(u32 flag) {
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

    handlers = *(ModeHandlers4*)((Callback*)&g_BattleCommandGridIconStepRoutines + offset);
    handlers.modes[SELF(PartyMember)->header.mode]();
    work = SELF(PartyMember);
    if ((work->header.flags != 0u) && (work->header.mode != 0u)) {
        func_800AE9C4(work->unk_04);
    }
}

/* Seed the panel task after the queued slot grid is filled. */
static inline void Battle_SeedQueuedSlotPanel(u8 unk14, u8 unk08) {
    g_UIPanelCurrent->u.addr.unk_14 = unk14;
    g_UIPanelCurrent->v.gauge.w     = unk08;
    g_UIPanelCurrent->v.gauge.h     = 0x11;
    g_UIPanelCurrent->state         = (u8)(g_UIPanelCurrent->state + 1);
}

/* func_800A40D0 */
u8 Battle_AddAbilityStat(u8 battler_index);

/* func_800AED5C */
u8 Battle_CanTarget(s32 selector, u32 battler_index);

PartyMember* Battle_FindActorEntry(u8 entry_id);
void         Battle_MoveRangeToward(BattleRange* target, s32 step);
u8           Battle_SelectStepRule(void);

/* func_800ABCE0 */
void Battle_InitEnemy(u8 enemy_slot, u16 enemy_index, s32 x, s32 y);

/* Add the queued text message and advance the battle UI state. The member declares temp. */
#define BATTLE_ADD_MESSAGE_AND_STEP() \
    temp = UI_MessageGetText(0x4000); \
    Battle_AddMessage(2, 0xFF, temp); \
    g_Battle.ui_mode += 1;

/* The panel cells this unit gives a role: each names the panel record it reads. */
#define PANEL_EQUIP_CATEGORY(panel) ((panel).v.work[0])
#define PANEL_ABILITY_TABS(panel)   ((panel).v.work[1])
#define PANEL_EQUIP_SLOT(panel)     ((panel).v.work[1])
#define PANEL_ABILITY_MEMBER(panel) ((panel).v.work[2])
#define PANEL_ABILITY_TYPE(panel)   ((panel).v.work[3])
#define PANEL_EQUIP_MEMBER(panel)   ((panel).v.work[4])

#endif
