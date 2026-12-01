#ifndef OVERLAY_WORLD00_FISHING_04_H
#define OVERLAY_WORLD00_FISHING_04_H

/* The world00/area030/04 world overlay's local declarations: the area work table, the
 * route-velocity tables, script state and handlers. Only this image includes
 * the file. */

#include "overlays/area/worlds/world00.h"
#include "area/fishing.h"
#include "game/item.h"
#include <stdio.h>

#define FISHING_ROW          ((Actor*)g_CurrentActor)
#define FISHING_ENTRY(index) (&((FishingSceneCue*)g_FishingSpecies)[(index)])

/* The fishing messages: indexes into the message table the pond loads at
 * AREA_MESSAGE_TABLE (the AREA030, AREA089 and AREA129 payload). */
typedef enum FishingMessageId {
    FISHING_MESSAGE_CAUTION          = 60,
    FISHING_MESSAGE_FISH             = 61,
    FISHING_MESSAGE_RETRY            = 62,
    FISHING_MESSAGE_EXIT             = 63,
    FISHING_MESSAGE_QUIT_PROMPT      = 64,
    FISHING_MESSAGE_TOO_MANY_ITEMS   = 65,
    FISHING_MESSAGE_EQUIP_ROD_LURE   = 80,
    FISHING_MESSAGE_EQUIP_ROD        = 81,
    FISHING_MESSAGE_EQUIP_LURE       = 82,
    FISHING_MSG_DATA_TITLE           = 96,
    FISHING_MSG_DATA_PAGE_HINT       = 97,
    FISHING_MESSAGE_HOW_TO_FISH      = 111,
    FISHING_MESSAGE_HOW_TO_PAGE_HINT = 112,
} FishingMessageId;

#define g_CurrentActor            ((u8*)g_CurrentActor)

/* The fish species the pond holds: the fish items from ITEM_JELLYFISH to ITEM_MACKEREL. */
#define FISHING_FISH_SPECIES      (ITEM_MACKEREL - ITEM_JELLYFISH + 1)

/* The pond camera follows the lure between these heights (16.16 cells); a
 * hooked fish out of the water is at FISHING_CATCH_HEIGHT. */
#define FISHING_CAMERA_Y_MIN      TO_COORD(21)
#define FISHING_CAMERA_Y_MAX      TO_COORD(60)
#define FISHING_CATCH_HEIGHT      TO_COORD_HALF(62)

#define FISHING_HEADER_SLIDE_STEP 16
#define FISHING_SHOP_COLUMNS_X    88
#define FISHING_SHOP_COLUMNS_Y    40
#define FISHING_SHOP_SLIDE_STEP   45
#define FISHING_EQUIP_PANEL_X     16
#define FISHING_ITEM_PANEL_X      164
#define FISHING_PANEL_CONTENT_Y   64
#define FISHING_CATCH_BAR_Y       78
#define FISHING_CATCH_ICON_X      128
#define FISHING_CATCH_ICON_Y      91
#define FISHING_CATCH_ICON_STEP   48
#define FISHING_CATCH_RANK_X      176
#define FISHING_CATCH_RANK_Y      156
#define FISHING_CATCH_ROW_Y       148
#define FISHING_CATCH_ROW_STEP    30
#define g_AreaScrollTargetY       (*(u32*)&g_AreaScrollTargetY)

/* The motion word at 0x34 is loaded as a whole, and 0x36 is its upper half. */
typedef union FishingMotion {
    s32 unk_34;

    struct {
        s16 unk_34;
        s16 cursor; /* the accessory selection row cursor */
    } half;
} FishingMotion;

ASSERT_SIZE(FishingMotion, 0x4);

/* The bounce accumulator at 0x3C is a word; the key at 0x3E is its upper
 * half, read and written on its own. */
typedef union FishingBounce {
    s32 unk_3C;

    struct {
        u16 unk_3C;
        s16 key;
    } half;
} FishingBounce;

ASSERT_SIZE(FishingBounce, 0x4);

/* The low cell of 0x38 is read as a byte and, by Fishing_StepCellSnap, as a
 * halfword over 0x38-0x39: the low half of the fixed-point y, whose sign bit
 * it keeps. */
typedef union FishingStateSlotLow {
    u8  unk_38; /* the byte at 0x38 */
    s16 pos_low;
} FishingStateSlotLow;

ASSERT_SIZE(FishingStateSlotLow, 0x2);

typedef struct FishingStateSlot {
    FishingStateSlotLow low;
    s16                 slot; /* the accessory slot of the selected row; Fishing_ShopDrawLureList */
} FishingStateSlot;

ASSERT_SIZE(FishingStateSlot, 4);

/* The cell at 0x38 is read as a word, as a byte and, at 0x3A, as a halfword
 * of its own.  The word holds the work record's y position in 16.16 fixed
 * point: Fishing_FishAppear writes 0x3E0000 - facing * 0xC0000, Fishing_CastInput
 * writes 0x410000, Fishing_LureFly subtracts 0x4000 and Fishing_FishStepHeading calls
 * it pos_y while calling 0x34 pos_x.  The accessory drawer Fishing_ShopDrawLureList
 * stores the accessory slot of the selected row in the 0x3A halfword. */
typedef union FishingStateY {
    s32              pos_y;
    FishingStateSlot slot;
} FishingStateY;

ASSERT_SIZE(FishingStateY, 4);

/* One cue row of g_FishingLureFlyCueSteps: the 16.16 fixed-point height offset and the
 * per-step delta; four rows, indexed by cue_index (Fishing_LureFly). */
typedef struct FishingCueStep {
    s32 height_offset;
    s32 step_delta;
} FishingCueStep;

ASSERT_SIZE(FishingCueStep, 0x08);

/* One row of g_FishingLureCastSteps: the 16.16 lure step and its limit, indexed by cue_index. */
typedef struct FishingCastStep {
    s32 step;
    s32 limit;
} FishingCastStep;

ASSERT_SIZE(FishingCastStep, 0x08);

/* The item pointer at 0x50 and the message text pointer at 0x54 are stored as
 * words and dereferenced as bytes. */
typedef union FishingItemPointer {
    u8* pointer;
    s32 raw;
} FishingItemPointer;

ASSERT_SIZE(FishingItemPointer, 0x4);

/* One fishing animation step: the animation func_8014D8D4 plays (bit 7 ends
 * the sequence), the next step index and the x/y deltas applied to the rod
 * position. D_801E207D..F are byte views of the following rows of D_801E207C. */
typedef struct FishingAnimationStep {
    s8 animation_id;
    u8 next_step;
    s8 delta_x;
    s8 delta_y;
} FishingAnimationStep;

ASSERT_SIZE(FishingAnimationStep, 0x4);

/* Scratchpad work area behind g_Self; widths follow the retail accesses. */
typedef struct FishingState {
    u8                            flags;
    u8                            handler_index;
    u8                            mode_index;
    u8                            sub_index;
    u8                            flag_04;
    u8                            pad_05[0x1];
    u8                            cue_index;
    u8                            counter_07;
    u8                            counter_08;
    u8                            timer;
    u8                            step_index;
    u8                            saved_index;
    s32                           pos_x;
    s32                           cursor_10; /* the icon cursor; it steps by 8 and stops at 0xAE */
    s32                           bounce_speed;
    u32                           step_delta;
    u32                           unk_1C;
    u32                           bounce_accel;
    u8                            active_flags;
    u8                            saved_25; /* a value copied in from the entry table */
    u8                            saved_26; /* a value copied in from the entry table */
    u8                            saved_value_27;
    u8                            saved_value_28;
    u8                            state_29;
    u8                            state_2A;
    u8                            pad_2B[0x1];
    u16                           unk_2C;
    u16                           origin_x; /* the panel's screen origin x */
    u16                           origin_y; /* the panel's screen origin y */
    u8                            pad_32[0x2];
    /* 0x34 */ FishingMotion      motion;
    /* 0x38 */ FishingStateY      y_38;
    /* 0x3C */ FishingBounce      bounce;
    /* 0x40 */ u32                unk_40;
    u32                           unk_44;
    u8                            counter_48;
    u8                            counter_49;
    u8                            column; /* the table column the row is read from */
    u8                            row_4B; /* the table row the entry comes from */
    u8                            pad_4C[0x4];
    /* 0x50 */ FishingItemPointer item;
    /* 0x54 */ FishingItemPointer text;
    u16                           flags_58;
    u16                           unk_5A;
    u8                            unk_5C;
    RGBS8                         tint; /* 0x5D: the fade step of each channel; -0x80 ends a channel */
    u32                           unk_60;
    u32                           unk_64;
    u32                           unk_68;
    u32                           unk_6C;
} FishingState;

ASSERT_OFFSET(FishingState, y_38, 0x38);
ASSERT_OFFSET(FishingState, tint, 0x5D);
ASSERT_SIZE(FishingState, 0x70);
STATIC_ASSERT(FishingState_slot_3A, DECOMP_OFFSETOF(FishingState, y_38.slot.slot) == 0x3A);

/* The 0x24-byte fishing scene cue rows at g_FishingSpecies, indexed by the work's
 * cue_index and selected by the g_FishingPromptSets queue table. scene_id is
 * the scene func_8014DD3C resolves; count limits the spawn facing. The rest is
 * not modelled. */
typedef struct FishingSceneCue {
    u16 scene_id;
    u16 hook_scene_id; /* the scene Fishing_FishFight selects when the fish bites */
    u8  pad_04[6];
    u8  count;
    u8  pad_0B[0x19];
} FishingSceneCue;

ASSERT_OFFSET(FishingSceneCue, scene_id, 0x00);
ASSERT_OFFSET(FishingSceneCue, count, 0x0A);
ASSERT_SIZE(FishingSceneCue, 0x24);

/* The world panel's selection state word at the head of each 0x98-byte field
 * work row; Fishing_HookedReel latches the pad state here and the byte at +1 is the
 * world mode. The rest of the row is the field work record. */
typedef struct FishingSelectionState {
    s32 state; /* 0x00 */
    u8  pad[0x94];
} FishingSelectionState;

ASSERT_SIZE(FishingSelectionState, 0x98);

/* One 0x10-byte panel icon row from D_801E2424: the CLUT origin, the quad
 * size and the U/V origin Fishing_DrawSprite copies into a sprite. */
typedef struct PanelIcon {
    s32 clut_x;
    s32 clut_y;
    u16 width;  /* 0x08 */
    u16 height; /* 0x0A */
    u8  u;      /* 0x0C */
    u8  v;      /* 0x0D */
    u8  pad_0E[2];
} PanelIcon;

ASSERT_OFFSET(PanelIcon, width, 0x08);
ASSERT_OFFSET(PanelIcon, height, 0x0A);
ASSERT_OFFSET(PanelIcon, u, 0x0C);
ASSERT_OFFSET(PanelIcon, v, 0x0D);
ASSERT_SIZE(PanelIcon, 0x10);

/* g_FishingLureRow selects a 0x14-byte row from D_801E2720. */
typedef struct FishingTarget {
    s32 unk_00;          /* 0x00 */
    s32 unk_04;          /* 0x04 */
    s32 unk_08;          /* 0x08 */
    u16 scene_record_id; /* 0x0C the scene record Area_SceneSelectRecord selects */
    u8  unk_0E;          /* 0x0E */
    u8  unk_0F;          /* 0x0F */
    u8  step_index;      /* 0x10 the step the fishing state resumes at */
    s8  chance;          /* 0x11 compared against RANDOM_MASK(0xF) */
    u8  pad_12[2];       /* 0x12 */
} FishingTarget;

ASSERT_OFFSET(FishingTarget, unk_00, 0x00);
ASSERT_OFFSET(FishingTarget, unk_04, 0x04);
ASSERT_OFFSET(FishingTarget, unk_08, 0x08);
ASSERT_OFFSET(FishingTarget, scene_record_id, 0x0C);
ASSERT_OFFSET(FishingTarget, unk_0E, 0x0E);
ASSERT_OFFSET(FishingTarget, unk_0F, 0x0F);
ASSERT_OFFSET(FishingTarget, step_index, 0x10);
ASSERT_OFFSET(FishingTarget, chance, 0x11);
ASSERT_OFFSET(FishingTarget, pad_12, 0x12);
ASSERT_SIZE(FishingTarget, 0x14);

/* One 0xA-byte panel texture cell: the U/V origin, the quad width, the extra V
 * span and the texture page word. The D_801E218C..D_801E2194 tables are
 * indexed by the panel style and read by Fishing_DrawWindowFill. */
typedef struct PanelTexture {
    u16 u;
    u16 v;
    u16 width;
    u16 v_span;
    u16 tpage;
} PanelTexture;

ASSERT_SIZE(PanelTexture, 0xA);

/* One two-byte panel anchor: signed x/y offsets from the column base. */
typedef struct FishingAnchors {
    Vec2S8 anchor[3];
} FishingAnchors;

ASSERT_SIZE(FishingAnchors, 6);

/* 17 rows of ten companion-overlay index bytes and the two zero bytes that
 * align D_801E31E0. */
typedef struct FishingCompanionCells {
    u8 cells[17][10];
    u8 align[2];
} FishingCompanionCells;

ASSERT_SIZE(FishingCompanionCells, 0xAC);

typedef struct FishingIcon {
    u8 icon;
    u8 offset;
    u8 first;
    u8 second;
} FishingIcon;

ASSERT_SIZE(FishingIcon, 0x4);

typedef struct FishingIcons {
    FishingIcon records[13];
} FishingIcons;

ASSERT_SIZE(FishingIcons, 0x34);

typedef struct FishingThreshold {
    u16 thresholds[13];
} FishingThreshold;

ASSERT_SIZE(FishingThreshold, 0x1a);

extern s16                   D_800396C0;
extern s16                   D_800396FE;
extern u8                    s_ShopMode;
extern u8                    D_800F724D;
extern u8                    D_800F724E;
extern u8                    D_800F724F;
extern u8                    D_8014403D;
extern u8                    D_80144124;
extern u8                    D_80144125;
extern u8                    D_8014412A;
extern u8                    D_8014412B;
extern u16                   D_80144154;
extern u8                    D_80144199;
extern u8                    D_8014419E;
extern u8                    D_8014420D;
extern u8                    D_80144216;
extern s32                   D_8014421C;
extern u16                   D_801442AC;
extern u16                   D_801442BE;
extern u8                    D_801454EC[];
extern s32                   D_80145EC4;
extern u8                    D_80145EDA;
extern u16                   D_80145EE8;
extern FishingSelectionState D_801468A4[];
extern u8                    D_80146918[];
extern Offset2               g_FacingOffsets[];
extern char                  D_801D0C04[];
extern char                  D_801D0C08[];
extern char                  D_801D0C10[];
extern char                  D_801D0C14[];
extern FishingAnchors        D_801D0C30;
/* The format that prints a catch row's count and score. */
extern char                  g_FishingCatchRowFormat[];
extern FishingIcons          g_FishingRankIcons;
extern FishingThreshold      D_801D0C70;
extern u8                    D_801D0C8C[];
extern Callback              g_FishingHUDStepHandlers[];
extern Callback              g_FishingHUDModeHandlers[];
extern Callback              g_FishingSubStepHandlers[];
extern Callback              g_FishingHUDInitStepHandlers[];
extern u8                    D_801E1D0C[];
extern Callback              g_FishingCastGaugeStepHandlers[];
extern Callback              g_FishingLureStepHandlers[];
extern FishingCastStep       g_FishingLureCastSteps[];
extern FishingCueStep        g_FishingLureFlyCueSteps[];
extern Callback              g_FishingActorRunHandlers[];
extern Callback              g_FishingReelGaugeStepHandlers[];
extern Callback              g_FishingPopupStepHandlers[];
extern u16                   D_801E1DA0[];
extern u8                    D_801E1E78[];
extern u32                   D_801E1E7C[];
extern u8                    D_801E1E80[];
extern u8                    D_801E1F14[];
extern u8                    D_801E1F16[];
extern u8                    g_FishingPromptSets[][4];
extern Callback              g_FishingPromptStepHandlers[];
extern Callback              g_FishingStepHandlers[];
extern Callback              g_FishingModeStepHandlers[];
extern Callback              D_801E1FD4[];
extern u8                    D_801E1FE8[];
extern u8                    D_801E1FE9[];
extern Callback              D_801E2000[];
extern u8                    D_801E2008[];
extern u8                    D_801E2009[];
extern u8                    D_801E200A[];
extern Callback              D_801E2014[];
extern s8                    D_801E2024[];
extern u8                    D_801E2025[];
extern s8                    D_801E2026[];
extern Callback              D_801E2048[];
extern u8                    D_801E2050[][8];
extern u8                    D_801E2070[][2];
extern Callback              D_801E2074[];
extern FishingAnimationStep  D_801E207C[];
extern Callback              D_801E20C4[];
extern FishingAnimationStep  D_801E20CC[];
extern u16                   D_801E2114[];
extern u16                   D_801E2120[];
extern PanelTexture          D_801E218C[];
extern u8                    D_801E21C0;
extern u8                    D_801E21CC[];
extern s32                   D_801E21D0;
extern u8                    D_801E21D4[];
extern u8                    D_801E21D9[];
extern Callback              g_FishingSceneModeHandlers[];
extern Callback              g_FishingEntryStepHandlers[];
extern Callback              g_FishingReadyStepHandlers[];
extern Callback              g_FishingCastStepHandlers[];
extern Callback              g_FishingWaitStepHandlers[];
extern Callback              g_FishingHookedStepHandlers[];
extern Callback              g_FishingFailStepHandlers[];
extern Callback              D_801E22B0[];
extern Callback              D_801E22BC[];
extern Callback              D_801E22C8[];
extern Callback              g_FishingMenuStepHandlers[];
extern Callback              g_FishingMenuTabHandlers[];
extern Callback              g_FishingMenuEquipStepHandlers[];
extern Callback              D_801E22FC[];
extern Callback              g_FishingExitStepHandlers[];
extern void (*g_FishingFishStepHandlers[])(void);
extern u8                    D_801E2330[][2]; /* the script and swim state of each swim heading */
extern Callback              g_FishingCellSnapStepHandlers[];
extern Callback              g_FishingCueStepHandlers[];
extern u16                   D_801E2354[];
extern s32                   D_801E2384[];
extern s32                   D_801E2388[];
extern s32                   D_801E238C[];
extern s32                   D_801E2390[];
extern PanelIcon             D_801E2424[];
extern u8                    D_801E2720[];
extern u8                    D_801E2748[];
extern u8                    D_801E28C4[];
extern u8                    D_801E28D0[];
extern u8                    D_801E28F4[];
extern s8                    D_801E28F8[];
extern u8                    D_801E2AB8[];
extern u8                    g_FishingSpecies[];
extern u8                    D_801E2ACA[];
extern u8                    D_801E2ACC[][sizeof(FishingSceneCue)];
extern u8                    D_801E2AD2[];
extern u8                    D_801E2AD3[];
extern u8                    D_801E2AD4[][sizeof(FishingSceneCue)];
extern u8                    D_801E2AD5[];
extern u8                    D_801E2AD7[];
extern u8                    D_801E2AD8[];
extern u8                    D_801E2ADA[];
extern s8                    g_FishingSpawnCounts[];
extern u8                    D_801E3044[30][8];
extern FishingCompanionCells g_FishingShopStock;
extern u8                    D_801E31E0[];
extern u8                    D_801E31E3;
extern u8                    D_801E31E4[];
extern u8                    D_801E31F0;
extern u8                    D_801E31F4;
extern u8                    D_801E31F8;
extern u8                    D_801E31FC;
extern u8                    D_801E3200;
extern u8                    g_FishingFullNoticeShown;
extern u8                    g_FishingHookedFish;
/* The equipped rod's row. */
extern FishingRod*           g_FishingRodRow;
extern FishingTarget*        g_FishingLureRow;
extern u8                    g_FishingNewRecord;

s32  Fishing_ShopDrawItemIcon(s32 x, s32 y, s32 item_id, s32 category, u8 selected);
void Area_DoNothing(void);
void Fishing_HUDInit(void);
void Fishing_HUDSlideIn(void);
void Fishing_HUDRunMode(void);
void Fishing_HUDSlideOut(void);
void Fishing_RunSubStep(void);
void Fishing_LoadAreaClut(void);
void Fishing_HUDTintBrighten(void);
void Fishing_CopyPlayerAnim(void);
void Fishing_RunHUDInitStep(void);
void Fishing_InitHUDClut(void);
void Fishing_HUDTintDarken(void);
void Fishing_SelectHUDMode(void);
void Fishing_CastGaugeInit(void);
void Fishing_CastGaugeSweep(void);
void Fishing_CastGaugeShowGear(void);
void Fishing_LureCast(void);
void Fishing_LureFly(void);
void Fishing_LureSettle(void);
void Fishing_LureFloat(void);
void Fishing_LureHooked(void);
void Fishing_ActorInit(void);
void Fishing_ActorFollow(void);
void Fishing_ReelGaugeInit(void);
void Fishing_ReelGaugeUpdate(void);
void Fishing_PopupInit(void);
void Fishing_PopupSlideIn(void);
void Fishing_PopupHold(void);
void Fishing_PopupSlideOut(void);
void Fishing_PromptInit(void);
void Fishing_PromptSlideIn(void);
void Fishing_PromptSpawnIcon(void);
void Fishing_PromptDrawTitle(void);
void Fishing_PromptHoldTitle(void);
void Fishing_DrawPanelHeader(void);
void Fishing_PromptSlideOut(void);
void Fishing_PromptPickText(void);
void Fishing_PromptScrollText(void);
void Fishing_PromptGrowGlyphs(void);
void Fishing_PromptScrollGlyphs(void);
void Fishing_PromptShrinkGlyphs(void);
void Fishing_InitCursor(void);
void Fishing_StepPanelBack(void);
void Fishing_DrawCue0(void);
void Fishing_DrawCue1(void);
void Fishing_ShopPageSlideIn(void);
void Fishing_CatchPageNext(void);
void Fishing_CatchPageSlideIn(void);
void Fishing_CatchPageShow(void);
void Fishing_CatchPageIconOut(void);
void Fishing_CatchPageIconIn(void);
void Fishing_CatchPageSlideOut(void);
void Fishing_RecordInit(void);
void func_801D5398(void);
void Fishing_RecordShow(void);
void func_801D5574(void);
void Fishing_RunSubStepByMode(void);
void Fishing_RunSubStep_801D576C(void);
void func_801D57B0(void);
void func_801D5958(void);
void func_801D5A48(void);
void Fishing_StepAnimationAndDraw(void);
void func_801D5B70(void);
/* Fishing_RunSubStep_801D5C48 */
/* Fishing_RunSubStep_801D5C48 */
void Fishing_RunSubStep_801D5C48(void);
void func_801D5C8C(void);
void Fishing_ScrollBanner(void);
/* Fishing_RunSubStep_801D6000 */
/* Fishing_RunSubStep_801D6000 */
void Fishing_RunSubStep_801D6000(void);
void func_801D6044(void);
void Fishing_ScrollTitleBanner(void);
void func_801D6414(void);
void Fishing_BlinkUntilTimeout(void);
/* Fishing_RunSubStep_801D6554 */
/* Fishing_RunSubStep_801D6554 */
void Fishing_RunSubStep_801D6554(void);
void func_801D6598(void);
void func_801D6684(void);
/* Fishing_RunSubStep_801D69E8 */
/* Fishing_RunSubStep_801D69E8 */
void Fishing_RunSubStep_801D69E8(void);
void func_801D6A2C(void);
void func_801D6CB0(void);
/* Fishing_RunSubStep_801D6EC4 */
/* Fishing_RunSubStep_801D6EC4 */
void Fishing_RunSubStep_801D6EC4(void);
void func_801D6F08(void);
void func_801D6F34(void);
void Fishing_DrawWindowFill(s16 x, s16 y, u8 height, u8 style);
void Fishing_DrawTabs(s32 x, s32 y, s32 flags);
void Fishing_ShopDrawRodList(s16 x, u16 y);
void Fishing_ShopDrawLureList(s16 panel_x, s16 panel_y);
void Fishing_ShopDrawEquipment(s16 x, s16 y);
s32  Fishing_DrawWindowFrame(s16 frame_x, u16 frame_y, s16 frame_width, s16 frame_height, u8 frame_mode);
void Fishing_EntryRun(void);
void Fishing_EntryBegin(void);
void Fishing_EntryWait(void);
void Fishing_EntryDone(void);
void Fishing_ReadyRun(void);
void Fishing_ReadyBegin(void);
void Fishing_ReadyWait(void);
void Fishing_ChooseAction(void);
void Fishing_ReadyPrompt(void);
void Fishing_QuitSlideIn(void);
void Fishing_QuitInput(void);
void Fishing_QuitSlideOut(void);
void Fishing_CautionSlideIn(void);
void Fishing_CautionInput(void);
void Fishing_CautionSlideOut(void);
void Fishing_CastRun(void);
void Fishing_CastStart(void);
void Fishing_CastInput(void);
void Fishing_CastWaitAnim(void);
void func_801DA78C(void);
/* Fishing_WaitRun */
/* Fishing_WaitRun */
void Fishing_WaitRun(void);
void Fishing_WaitStart(void);
void Fishing_WaitInput(void);
void Fishing_WaitCameraBack(void);
void Fishing_WaitEnd(void);
void Fishing_HookedRun(void);
void Fishing_HookedStart(void);
void Fishing_HookedWaitBanner(void);
void Fishing_HookedReel(void);
void Fishing_CatchRecord(void);
void Fishing_CatchBarSlideIn(void);
void Fishing_CatchIconSlideIn(void);
void Fishing_CatchRowSlideIn(void);
void Fishing_CatchCountLength(void);
void Fishing_CatchRankSlideIn(void);
void Fishing_CatchPage(void);
void func_801DBD6C(void);
void Fishing_CatchWaitConfirm(void);
void Fishing_CatchWaitAnyButton(void);
void Fishing_CatchChoose(void);
void Fishing_CatchSlideOut(void);
/* Fishing_RunFailStep */
/* Fishing_RunFailStep */
void Fishing_RunFailStep(void);
void Fishing_LureConsume(void);
void Fishing_FailWaitBanner(void);
void Fishing_EndWait(void);
/* Fishing_RunSubStep_801DC590 */
/* Fishing_RunSubStep_801DC590 */
void Fishing_RunSubStep_801DC590(void);
void Fishing_AdvanceToSubState4(void);
/* Fishing_RunSubStep_801DC64C */
/* Fishing_RunSubStep_801DC64C */
void Fishing_RunSubStep_801DC64C(void);
void Fishing_AdvanceToSubState5(void);
/* Fishing_RunSubStep_801DC708 */
/* Fishing_RunSubStep_801DC708 */
void Fishing_RunSubStep_801DC708(void);
void Fishing_EntryStart(void);
void Fishing_EntryEnd(void);
void Fishing_MenuRun(void);
void Fishing_MenuOpen(void);
void Fishing_MenuWaitOpen(void);
void Fishing_MenuTabSelect(void);
void Fishing_MenuTabRun(void);
/* Fishing_MenuEquipRun */
/* Fishing_MenuEquipRun */
void Fishing_MenuEquipRun(void);
void Fishing_MenuEquipCategory(void);
void Fishing_MenuEquipList(void);
void Fishing_MenuEquipConfirm(void);
void Fishing_MenuRecordPage(void);
void Fishing_MenuHowToPage(void);
void Fishing_MenuClose(void);
/* Fishing_RunSubStep_801DD95C */
/* Fishing_RunSubStep_801DD95C */
void Fishing_RunSubStep_801DD95C(void);
void func_801DD9A0(void);
void Fishing_ResumeWhenCameraStops(void);
/* Fishing_RunExitStep */
/* Fishing_RunExitStep */
void Fishing_RunExitStep(void);
void Fishing_StartFadeOut(void);
void Fishing_ExitToEntry(void);
void Fishing_FadeInScene(void);
void Fishing_ResumeWhenWindowIdle(void);
void Fishing_FailStart(void);
void Fishing_BannerRequest(s8 request);
void Fishing_FishAppear(void);
void Fishing_FishSwim(void);
void Fishing_FishTurn(void);
void func_801DECDC(void);
void Fishing_FishFight(void);
/* Fishing_RunCellSnapStep */
/* Fishing_RunCellSnapStep */
void Fishing_RunCellSnapStep(void);
void Fishing_StartCellSnap(void);
void Fishing_StepCellSnap(void);
/* Fishing_RunCueStep */
/* Fishing_RunCueStep */
void Fishing_RunCueStep(void);
void Fishing_StartCueScene(void);
void Fishing_WaitCueFlags(void);
void func_801E023C(void);
void Fishing_FishStepHeading(void);

/* When the AREA030 state byte is 3, arm the selection cue and advance the
 * sub-state, then run the shared world update. */
static inline void Fishing_AdvanceSubState(u8 sub_state) {
    if (g_SpawnedActors[4].header.mode == 3) {
        SND_SeqStop(0, 1);
        SND_BGMPlay(0x28, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        Fishing_BannerRequest(sub_state);
        SELF(FishingState)->sub_index += 1;
    }
    Script_AnimStepLoop();
}

/* Draw the area030 cue row and its cell; the cell drawer is the overlay's
 * accessory drawer or the default drawer. */
static inline void Fishing_DrawCue(u8 accessory_cue) {
    FishingState* record;
    s32           mask;

    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    mask = 0;
    if (D_80145E93[0] >= 3u) {
        record = SELF(FishingState);
        mask   = BIT(record->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
    Fishing_ShopDrawEquipment(FISHING_EQUIP_PANEL_X, FISHING_PANEL_CONTENT_Y);
    if (accessory_cue) {
        Fishing_ShopDrawLureList(FISHING_ITEM_PANEL_X, FISHING_PANEL_CONTENT_Y);
    } else {
        Fishing_ShopDrawRodList(FISHING_ITEM_PANEL_X, FISHING_PANEL_CONTENT_Y);
    }
}

/* The accessory slot list sits this far past the panel style byte. */
#define FISHING_ACCESSORY_SLOT_OFFSET 0x87A
/* The accessory slot list: one byte per slot, naming the accessory type. */
#define FISHING_ACCESSORY_SLOT_COUNT  128
/* Each accessory row is one icon cell tall. */
#define FISHING_ACCESSORY_ROW_HEIGHT  13

#endif
