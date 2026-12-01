#ifndef OVERLAY_ETC_SHOP_00_H
#define OVERLAY_ETC_SHOP_00_H

/* The shop overlay's local declarations. */

#include "game/character.h"
#include "scenario/party.h"
#include "shared/etc.h"
#include "menu/save_data.h"
#include <string.h>
#include <stdio.h>

/* FAKE: the callers read the cost as s32, the width the real prototype (u8) lacks. */
#define Char_AbilityGetCost           ((s32 (*)(u8, u8, u8))Char_AbilityGetCost)

/* Antique IDs: GAME.EMI item table, @source: wiki:data/records#gameemi-fixed-tables. */
#define SHOP_ANTIQUE_FIRST            ITEM_CLAY_VASE
#define SHOP_ANTIQUE_COUNT            (ITEM_DRAGON_TEAR - ITEM_CLAY_VASE + 1U)
#define SHOP_ANTIQUE_PRICE_MULTIPLIER 50

/* The game clock's seconds byte. */
#define SHOP_CLOCK_SECONDS_ADDR       0x8014496E
#define g_SceneFlags                  ((u8**)&g_SceneFlags)
#define g_AreaLoads                   ((s32**)g_AreaLoads)

/* Kept: as an inline the frame grows 4 bytes (0xBC, retail 0xB8) and the do/while form moves bytes. */
#define ETC_DRAW_CURSOR(row_y, icon, frame)                        \
    WinDrawCueText(MENU_PROMPT_X, (row_y), *cursor_byte + (icon)); \
    counter = &D_80148654;                                         \
    count   = *counter;                                            \
    count--;                                                       \
    *counter = count;                                              \
    if (count == 0 || g_PadStates[0].pressed != 0) {               \
        *counter = (frame);                                        \
        *cursor_byte += 1;                                         \
        if (*cursor_byte == (palette_index & BYTE_MASK)) {         \
            return 1;                                              \
        }                                                          \
    }                                                              \
    return 0

/* Kept: the cue counter is a global lvalue; as an inline taking its address, the first lui moves from $v1 to $v0 in both members. */
#define ETC_ADVANCE_CUE_AFTER_COUNTDOWN(cue_counter) \
    do {                                             \
        u8* counter;                                 \
        u8  count;                                   \
                                                     \
        Shop_ClearScreenTile();                      \
        counter = &D_80148654;                       \
        count   = *counter;                          \
        if (count != 0) {                            \
            count--;                                 \
            *counter = count;                        \
            if (count != 0) {                        \
                return;                              \
            }                                        \
        }                                            \
        if ((SND_XAIsIdle() & BYTE_MASK) != 0) {     \
            count         = (cue_counter);           \
            (cue_counter) = count + 1;               \
            UI_ModeSet(UI_MODE_FADE_IN);             \
        }                                            \
    } while (0)

ASSERT_OFFSET(MenuListPanel, pos, 0x04);
ASSERT_OFFSET(MenuListPanel, type, 0x08);
ASSERT_OFFSET(MenuListPanel, flags, 0x09);
ASSERT_OFFSET(MenuListPanel, source, 0x0A);
ASSERT_OFFSET(MenuListPanel, unk_0C, 0x0C);
ASSERT_OFFSET(MenuListPanel, selected, 0x0D);
ASSERT_OFFSET(MenuListPanel, unk_10, 0x10);
ASSERT_OFFSET(MenuListPanel, names, 0x20);

/* SAVE_AccessFile read for its s8 result. */
typedef s8 (*SaveAccessCallback)(s32, s32, s32, s32, s32);

/* The scratchpad work row behind g_Self while Shop_CampRestRestoreArea fills it from the selection table (three words per row). */
typedef struct ShopSelection {
    u8  pad_00[0x34];
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
} ShopSelection;

ASSERT_OFFSET(ShopSelection, unk_34, 0x34);
ASSERT_SIZE(ShopSelection, 0x40);

/* D_801E60EC: the save message shown during the timed wait, named for the step it precedes. */
enum {
    SAVE_WAIT_OVERWRITE  = 20,
    SAVE_WAIT_FORMAT     = 21,
    SAVE_WAIT_CREATE     = 22,
    SAVE_WAIT_CARD_CHECK = 23,
    SAVE_WAIT_SCAN       = 25,
};

extern u8          D_80143BB4;
extern s16         D_80148340;
extern u8          D_80148355;
extern u8          D_8014835F;
extern u8          D_80148360;
extern u8          D_80148361;
extern u8          D_80148382;
extern u8          D_80148383;
extern u8          D_8014839C;
extern u8          D_801483A7;
extern u8          D_801483CB;
extern u8          D_801483EF;
extern u8          D_80148434;
extern u8          D_80148435;
extern u8          D_80148436;
extern u8          D_80148437;
extern u8          D_80148438;
extern u8          D_80148439;
extern u16         D_8014843C;
extern u16         D_8014843E;
extern u8*         D_80148470;
extern s8          D_80148480;
extern u8*         D_80148494;
extern u8          D_80148601;
extern u8          D_80148602;
extern s16         D_80148628;
extern s16         D_8014862A;
extern u8*         D_80148644;
extern u8          D_80148654;
extern u8          D_80148656;
extern s8          D_80148658;
extern s8          D_80148659;
extern s8          D_8014865A;
extern volatile u8 D_8014865F;
extern u8*         D_8018E7CC;
extern u8          g_SaveCardDirectory[];
extern u8*         g_ItemCategoryIds[];
extern u8*         g_ItemCategoryCounts[];
extern ShopStock   g_GameShopStock[SHOP_COUNT];
extern char        D_801D0C1C[];
extern char        D_801D0C20[];
extern char        D_801D0C68[];
extern char        D_801D0C94[];
extern char        D_801D0C98[];
extern char        D_801D0CDC[];
extern char        g_MenuStatFormat[];
extern char        g_MenuCurrentValueFormat[];
extern char        g_MenuMaxValueFormat[];
extern char        g_MenuExperienceFormat[];
extern char        g_MenuExperienceBlank[];
extern char        g_MenuZennyFormat[];
extern char        g_MenuClockFormat[];
extern char        g_SaveSlotLevelFormat[];
extern char        g_SaveSlotTimeFormat[];
extern char        g_SaveSlotTimeColon[];
extern char        g_SaveCardPortLabelFirst[];
extern char        g_SaveCardPortLabelSecond[];
extern char        D_801D0E60[];
extern char        D_801D0E64[];
extern char        D_801D0E68[];
extern char        D_801D0E70[];
extern char        D_801D0E78[];
extern char        D_801D0E7C[];
extern char        D_801D0E84[];
extern char        D_801D0E88[];
extern char        D_801D0E90[];
extern char        D_801D0E98[];
/* Entries of the step handler tables. */
#define MENU_SCREEN_COUNT        11
#define SHOP_STEP2_COUNT         5
#define SHOP_STEP2_SUB0_COUNT    2
#define SHOP_STEP2_SUB1_COUNT    1
#define SHOP_STEP2_SUB2_COUNT    8
#define SHOP_STEP2_SUB3_COUNT    5
#define INN_STEP_COUNT           5
#define INN_MENU_STATE_COUNT     6
#define INN_REST_STATE_COUNT     7
#define INOCULATION_STEP_COUNT   8
#define PARTY_SWAP_STEP_COUNT    4
#define PARTY_SWAP_SUB0_COUNT    3
#define PARTY_SWAP_SUB3_COUNT    4
#define SKILL_INK_STEP_COUNT     5
#define SKILL_INK_SUB2_COUNT     5
#define SKILL_INK_SUB3_COUNT     3
#define SHOP_STEP8_COUNT         4
#define SHOP_STEP8_SUB2_COUNT    5
#define SHOP_STEP9_COUNT         3
#define SHOP_STEP9_SUB0_COUNT    2
#define SHOP_STEP9_SUB1_COUNT    3
#define SHOP_STEP9_SUB2_COUNT    3
#define SHOP_STEP10_COUNT        7
#define SAVE_STATE_COUNT         21

/* Entries of the panel handler tables. */
#define SHOP_MODE_COUNT          19
#define SHOP_PANEL0_STATE_COUNT  3
#define SHOP_PANEL1_STATE_COUNT  3
#define SHOP_PANEL2_STATE_COUNT  3
#define SHOP_PANEL5_STATE_COUNT  5
#define SHOP_PANEL6_STATE_COUNT  3
#define SHOP_PANEL7_STATE_COUNT  4
#define SHOP_PANEL9_STATE_COUNT  3
#define SHOP_PANEL11_STATE_COUNT 5
#define SHOP_PANEL12_STATE_COUNT 5
#define SHOP_PANEL13_STATE_COUNT 3
#define SHOP_PANEL15_STATE_COUNT 4
#define SHOP_PANEL16_STATE_COUNT 3
#define SHOP_PANEL17_STATE_COUNT 3
#define SHOP_PANEL18_STATE_COUNT 3

extern Callback      g_MenuScreenStepHandlers[MENU_SCREEN_COUNT];
extern Callback      g_ShopScreenStepHandlers[SHOP_STEP2_COUNT];
extern Callback      g_ShopOpenStepHandlers[SHOP_STEP2_SUB0_COUNT];
extern Callback      g_ShopCommandChoiceStepHandlers[SHOP_STEP2_SUB1_COUNT];
extern Callback      g_ShopBuyStepHandlers[SHOP_STEP2_SUB2_COUNT];
extern Callback      g_ShopSellStepHandlers[SHOP_STEP2_SUB3_COUNT];
extern Callback      g_ShopSellOnlyStepHandlers[SHOP_STEP8_COUNT];
extern Callback      g_ShopSellOnlySellStepHandlers[SHOP_STEP8_SUB2_COUNT];
extern u8            D_801E51E8[0xDC];
extern Callback      g_InnStepHandlers[INN_STEP_COUNT];
extern Callback      g_InnMenuStepHandlers[INN_MENU_STATE_COUNT];
extern Callback      g_InnRestStepHandlers[INN_REST_STATE_COUNT];
extern Callback      g_SaveStepHandlers[SAVE_STATE_COUNT];
extern Callback      g_ShopCampRestStepHandlers[SHOP_STEP10_COUNT];
extern s32           D_801E537C[];
extern s32           D_801E5380[];
extern s32           D_801E5384[];
extern const char*   D_801E5434[];
extern Callback      g_InoculationStepHandlers[INOCULATION_STEP_COUNT];
extern SpriteRunPart g_MenuCharacterFrameSprites[47];
extern SpriteRunPart g_MenuCaptionRight[4];
extern SpriteRunPart g_MenuClockCaption[6];
extern SpriteRunPart g_MenuCommandFrame[8];
extern SpriteRunPart g_MenuCommandFrameSelected[8];
extern SpriteRunPart g_MenuListTab2OffSprites[4];
extern SpriteRunPart g_MenuListTab2OnSprites[4];
extern char          g_MenuInventoryCountFormat[];
extern SpriteRunPart g_MenuListTab1OffSprites[4];
extern SpriteRunPart g_MenuListTab1OnSprites[4];
extern SpriteRunPart g_MenuExperienceSprites[30];
extern u8            D_801E5814[];
extern u8            D_801E581C[];
extern u8            g_MenuLabelAgility[];
extern u8            g_MenuEquipRowIcons[];
extern u8            g_MenuLabelEquip[];
extern u8            D_801E5844[];
extern u8            D_801E5848[];
extern u8            g_MenuPortraitAtlas[];
extern u8            D_801E5880[];
extern u8            g_MenuCaptionIcon[];
extern u8            g_MenuClockColon[];
extern u8*           g_MenuCommandLabels[];
extern u8            g_MenuCommandRows[][5];
extern u8*           g_MenuAbilityListNames[4];
extern u8            D_801E5BC8[];
extern Callback      g_PartySwapStepHandlers[PARTY_SWAP_STEP_COUNT];
extern Callback      g_PartySwapOpenStepHandlers[PARTY_SWAP_SUB0_COUNT];
extern Callback      g_PartySwapReplaceStepHandlers[PARTY_SWAP_SUB3_COUNT];

typedef VECTOR BoatPartyPos;

extern BoatPartyPos  g_ShopBoatPartyPositions[PARTY_SLOT_COUNT];
extern Pos2          g_ShopFacingSteps[8];
extern u8            D_801E5C68[];
extern u8            D_801E5C70[];
extern SpriteRunPart g_ShopLine1Run[4];
extern SpriteRunPart g_ShopLine2Run[4];
extern SpriteRunPart g_ShopLine1FlagRun[4];
extern SpriteRunPart g_ShopLine3Run[4];
extern SpriteRunPart g_ShopLine3FlagRun[4];
extern SpriteRunPart g_ShopSkillInkCaptionLeft[4];
extern SpriteRunPart g_ShopSkillInkCaptionMiddle[3];
extern SpriteRunPart g_ShopSkillInkCaptionRight[4];
extern Callback      g_SkillInkStepHandlers[SKILL_INK_STEP_COUNT];
extern Callback      g_SkillInkSub2StepHandlers[SKILL_INK_SUB2_COUNT];
extern Callback      g_SkillInkSub3StepHandlers[SKILL_INK_SUB3_COUNT];
extern u8            D_801E5D1C[];
extern Callback      g_AbilityStockCommands[];
extern u8            D_801E5D38[];
extern Callback      g_ShopStep9StepHandlers[SHOP_STEP9_COUNT];
extern Callback      g_ShopStep9Sub0StepHandlers[SHOP_STEP9_SUB0_COUNT];
extern Callback      g_ShopStep9Sub1StepHandlers[SHOP_STEP9_SUB1_COUNT];
extern Callback      g_ShopStep9Sub2StepHandlers[SHOP_STEP9_SUB2_COUNT];
extern Callback      g_ShopPanelModeHandlers[SHOP_MODE_COUNT];
extern void (*g_ShopMessageStepHandlers[SHOP_PANEL0_STATE_COUNT])();
extern Callback           g_ShopCommandsStepHandlers[SHOP_PANEL2_STATE_COUNT];
extern Callback           g_ShopZennyStepHandlers[SHOP_PANEL1_STATE_COUNT];
extern u16                D_801E5DD8[];
extern Callback           g_ShopEquipStatStepHandlers[SHOP_PANEL5_STATE_COUNT];
extern Callback           g_ShopEquipmentStepHandlers[SHOP_PANEL6_STATE_COUNT];
extern Callback           g_ShopItemsStepHandlers[SHOP_PANEL7_STATE_COUNT];
extern u8                 D_801E5E0C[];
extern u8                 D_801E5E1C[];
extern Callback           g_ShopInventoryStepHandlers[SHOP_PANEL9_STATE_COUNT];
extern u8                 D_801E5E38[];
extern Callback           g_ShopAbilityStockStepHandlers[SHOP_PANEL11_STATE_COUNT];
extern Callback           g_ShopSkillListStepHandlers[SHOP_PANEL12_STATE_COUNT];
extern Callback           g_ShopCharacterStepHandlers[SHOP_PANEL13_STATE_COUNT];
extern SpriteRunPart      g_MenuSortWindowHeader[12];
extern SpriteRunPart      g_MenuSortRowFrame[3];
extern SpriteRunPart      g_MenuSortWindowFooter[15];
extern u32                D_801E5EFC[];
extern u8                 D_801E5F0C;
extern u8                 D_801E5F0D[];
extern Callback           g_ShopPanel15StepHandlers[SHOP_PANEL15_STATE_COUNT];
extern Callback           g_ShopCueStepHandlers[SHOP_PANEL16_STATE_COUNT];
extern Callback           g_ShopPanel17StepHandlers[SHOP_PANEL17_STATE_COUNT];
extern Callback           g_ShopSkillInkCountStepHandlers[SHOP_PANEL18_STATE_COUNT];
extern SpriteRunPart      g_ShopMasterLine1Run[4];
extern SpriteRunPart      g_ShopMasterLine2Run[4];
extern char               D_801E5F60[];
extern u32                D_801E5F68;
extern u8*                D_801E5FC0[];
extern MenuPortraitSprite g_ShopPortraitAtlas[12];
extern u8                 D_801E603C;
extern u8                 D_801E6040;
extern s8                 g_ShopStockIndex;
extern u8                 g_ShopItemCategory;
extern u8                 g_ShopItemId;
extern u8                 g_ShopItemCount;
extern u8                 D_801E6054;
extern u8                 D_801E6058;
extern s32                g_ShopItemCountMax;
extern s32                g_ShopItemPrice;
extern u16                g_ShopPricePercent;
extern u8                 D_801E606C;
extern u8                 D_801E607C;
extern u8                 D_801E6080;
extern u8                 D_801E6088;
extern u8                 D_801E608C;
extern u8                 D_801E6094;
extern u8                 D_801E60EC;
extern u8                 D_801E60F0;
extern u8                 D_801E60F4;
extern u8                 D_801E60F8;
extern u8                 D_801E60FC;
extern s16                D_801E6100[];
extern u8                 D_801E6108;
extern u8                 D_801E610C;
extern u8                 D_801E6110;
extern u8                 D_801E6144[0x80];
extern u8                 D_801E61C4[0x80];
extern u8                 D_801E6244[];
extern u8                 D_801E6248[];
extern u8                 D_801E6249[];
extern u8                 D_801E6250;
extern u8                 D_801E6254;
extern u8                 D_801E6258;
extern u8                 D_801E625C;
extern volatile u8        D_801E6260;
extern u8                 D_801E6264[];

void Menu_DrawFormationPreview(u16 x, u16 y, u8 index, u8 blink, s32 angle);
/* func_801AF930; sig-kept: the retail callers narrow x and y to s16 and pass the ability record. */
void UI_ListDrawAbilityRow(s16 x, s16 y, u8 shade, u8 element, volatile Ability* ability, u8 cost, u8 flags);
void Menu_SelectScreen(void);
void Menu_ScreenStep1(void);
void Shop_RunScreen(void);
void Shop_RunOpen(void);
void Shop_OpenSlideIn(void);
void Shop_OpenWait(void);
void Shop_RunCommandChoice(void);
void Shop_RunBuy(void);
void Shop_BuyOpen(void);
void Shop_BuyChooseItem(void);
void Shop_BuyChooseCount(void);
void Shop_BuyConfirm(void);
void Shop_BuyAskEquip(void);
void Shop_BuyChooseMember(void);
void Shop_BuyEquip(void);
void Shop_BuyEquipMessage(void);
void Shop_RunSell(void);
void Shop_SellOpen(void);
void Shop_SellChooseItem(void);
void Shop_SellChooseCount(void);
void Shop_SellConfirm(void);
void Shop_SellEnd(void);
void Shop_WaitClose(void);
void Shop_SellOnlyOpen(void);
void Shop_SellOnlySlideIn(void);
void Shop_RunSellOnlySell(void);
void Shop_SellOnlyClose(void);
s32  Shop_ApplyPercent(s32 value, s32 percent);
u32  Shop_GetSellPrice(ItemCategory category, s32 item_id, s32 antique_shop);
void Menu_RunInn(void);
void Menu_InnOpen(void);
void Menu_RunInnMenu(void);
void Menu_InnMenuHeaderIn(void);
void Menu_InnMenuAskStay(void);
void Menu_InnMenuChoiceIn(void);
void Menu_InnMenuChooseStay(void);
void Menu_InnMenuNoMoney(void);
void Menu_InnMenuChoiceOut(void);
void Menu_RunInnRest(void);
void Menu_InnRestFadeOut(void);
void Menu_InnRestWaitFade(void);
void Menu_InnRestPlayJingle(void);
void Menu_InnRestWaitJingle(void);
void Menu_InnRestAskSave(void);
void Menu_InnRestWaitSaveAnswer(void);
void Menu_InnRestEnd(void);
void SAVE_DispatchState(void);
void Menu_SaveBegin(void);
void Menu_SaveWaitCardCheck(void);
void Menu_SaveCheckCards(void);
void Menu_SavePortTabsIn(void);
void Menu_SaveChoosePort(void);
void Menu_SaveScanPort(void);
void Menu_SavePortTabsOut(void);
void Menu_SaveSlotsIn(void);
void Menu_SaveChooseSlot(void);
void Menu_SaveConfirmOverwrite(void);
void Menu_SaveOverwriteSlot(void);
void Menu_SaveSlotsOut(void);
void Menu_SaveReportResult(void);
void Menu_SaveConfirmCreate(void);
void Menu_SaveCreateSlot(void);
void Menu_SaveAskFormat(void);
void Menu_SaveConfirmFormat(void);
void Menu_SaveFormatCard(void);
void Menu_SaveAskNext(void);
void Menu_SaveWaitMessage(void);
void Menu_SaveWaitAnswer(void);
void Menu_InnClose(void);
void Shop_RunCampRest(void);
void Shop_CampRestPauseMusic(void);
void Shop_CampRestRestoreArea(void);
void Shop_CampRestPlayJingle(void);
void Shop_CampRestWaitJingle(void);
void Shop_CampRestWaitFade(void);
void Shop_CampRestDone(void);
void Shop_CampRestWaitMessage(void);
void Shop_RestoreParty(s32 reset_slots);
void SAVE_BuildSlotImage(void);
void Menu_SaveCopySlotRow(u8 slot_index, u8* source_record);
void Menu_InnDrawChoiceWindow(s32 strip_x, s32 strip_y);
void Shop_ClearScreenTile(void);
void func_801D6F00(void);
/* Menu_ClearSaveSlots */
void Menu_ClearSaveSlots(void);
void Menu_RunInoculation(void);
void Menu_InoculationSlideIn(void);
void Menu_InoculationChooseMember(void);
void Menu_InoculationChooseType(void);
void Menu_InoculationConfirm(void);
void Menu_InoculationSlideOut(void);
void Menu_InoculationDoneMessage(void);
void Menu_InoculationQuitMessage(void);
void Menu_InoculationRefuseMessage(void);
void Menu_DrawCharacterWindow(s32 px, s32 py, u8 character_index, s32 shaded, s32 unused);
void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index);
void Menu_DrawEquipmentPanel(s16 x, s16 y, u8 record_index);
void Menu_DrawPortrait(s32 sprite_x, s32 sprite_y, s32 atlas_index, s32 shade_mode);
void Menu_DrawCharacterPortrait(u16 sprite_x, u16 sprite_y, u8 atlas_index, u8 shade_mode);
void Menu_DrawIcon(u16 sprite_x, u16 sprite_y, u8 icon_column, u8 shade_mode);
void Menu_DrawPanelIcon(u16 icon_x, u16 icon_y, s32 icon_u, s32 icon_v, u16 icon_clut, u8 icon_shade);
void Menu_DrawPlayTimeWindow(u16 panel_x, u16 panel_y);
void Menu_DrawCommandRow(s16 x, s16 y, u8 row, u8 selected, s32 unused);
u16  Item_GetPrice(ItemCategory category, s32 item_id);
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
void Menu_DrawEquipStatWindow(u16 x, u16 y, u8 character_index, u8 item_type, u8 item_id);
void Menu_DrawWindowFrame(s16 x, s16 y, u8 width, u8 height);
void Menu_DrawInventoryWindow(MenuPanelTask* task);
void SAVE_DrawSlot(u8 index, s32 left, s32 top, SaveSlotRow* slot);
void SAVE_DrawPortTabs(s16 x, s16 y, u32 tab_flags, u8 port, u8 variant);
void Menu_RunPartySwap(void);
void Menu_RunPartySwapOpen(void);
void Menu_PartySwapOpenInit(void);
void Menu_StartFadeIn(void);
void Menu_PartySwapOpenWait(void);
void Menu_PartySwapSlideIn(void);
void Menu_PickPartyMember(void);
void Menu_RunPartySwapReplace(void);
void Menu_PartySwapReplaceOpen(void);
void Menu_PartySwapReplaceWait(void);
void Menu_PartySwapReplaceChoose(void);
void Menu_PartySwapReplaceEnd(void);
void func_801DF00C(s32 panel_x, s32 panel_y);
void Menu_RunSkillInk(void);
void Menu_SkillInkOpen(void);
void Menu_SkillInkChooseCommand(void);
void Menu_RunSkillInkSub2(void);
void Menu_SkillInkSub2Step0(void);
void Menu_SkillInkSub2Step1(void);
void Menu_SkillInkSub2Step2(void);
void Menu_SkillInkSub2Step3(void);
void Menu_SkillInkSub2Step4(void);
void Menu_RunSkillInkSub3(void);
void Menu_SkillInkSub3Step0(void);
void Menu_SkillInkSub3Step1(void);
void Menu_SkillInkSub3Step2(void);
void Menu_SkillInkWaitClose(void);
void Shop_DrawAbilityStock(MenuPanelTask* task);
void Shop_DrawSkillList(MenuPanelTask* task);
void Menu_RunAbilityStockSort(s32 cursor_row);
void Menu_PackAbilityStock(void);
void Menu_SortAbilityStockByCostDescending(void);
void Menu_SortAbilityStockByCostAscending(void);
void Shop_DrawSkillInkCount(s16 panel_x, s16 panel_y);
void Shop_RunStep9(void);
void Shop_RunStep9Sub0(void);
void Shop_Step9Sub0Step0(void);
void Shop_Step9Sub0Step1(void);
void Shop_RunStep9Sub1(void);
void Shop_Step9Sub1Step0(void);
void Shop_Step9Sub1Step1(void);
void Shop_Step9Sub1Step2(void);
void Shop_RunStep9Sub2(void);
void Shop_Step9Sub2Step0(void);
void Shop_Step9Sub2Step1(void);
void Shop_Step9Sub2Step2(void);
void Menu_IdleStep(void);
void Menu_MessagePanel(void);
void UI_PanelSlideOutTask_801E2948(void);
void UI_PanelSlideInTaskTop_801E2988(void);
void Menu_CommandsPanel(void);
void UI_PanelSlideOutTask_801E2A30(void);
void Menu_AdvancePanelY(void);
void Menu_ZennyPanel(void);
void Shop_ZennyPanelSlideOut(void);
void Menu_AdvancePanelY_801E2B54(void);
void Menu_CursorFramePanel(void);
void Menu_EquipStatPanel(void);
void Menu_RetreatPanelX_801E2C9C(void);
void UI_PanelSlideRight_801E2CDC(void);
void Shop_EquipStatPanelSlideUp(void);
void Shop_EquipStatPanelSlideToMember(void);
void Menu_EquipmentPanel(void);
void Menu_RetreatPanelX(void);
void UI_PanelSlideRight_801E2E70(void);
void Menu_ItemsPanel(void);
void UI_PanelSlideOutOption_801E31C4(void);
void UI_PanelSlideLeft_801E3204(void);
void UI_PanelSlideLeft_801E3244(void);
void Shop_PanelMode8(void);
void Menu_InventoryPanel(void);
void UI_PanelSlideOutOption_801E3774(void);
void UI_PanelSlideLeft_801E37B4(void);
void Shop_PanelMode10(void);
void Shop_AbilityStockPanel(void);
void UI_PanelSlideOutOption_801E3BF8(void);
void UI_PanelSlideLeft_801E3C38(void);
void UI_PanelSlideRight_801E3C78(void);
void UI_PanelSlideLeft(void);
void Shop_SkillListPanel(void);
void UI_PanelSlideOutOption_801E3D4C(void);
void UI_PanelSlideLeft_801E3D8C(void);
void UI_PanelSlideLeft_801E3DCC(void);
void UI_PanelSlideRight_801E3E0C(void);
void Menu_CharacterPanel(void);
void Menu_RetreatPanelX_801E3EB4(void);
void UI_PanelSlideRight_801E3EF4(void);
void Shop_PanelMode14(void);
void Shop_PanelMode15(void);
void Shop_Panel15Step1(void);
void UI_PanelSlideRight_801E42B8(void);
void UI_PanelSlideLeft_801E42F8(void);
void Shop_CuePanel(void);
void UI_PanelSlideOutOption_801E438C(void);
void UI_PanelSlideLeft_801E43CC(void);
void Shop_PanelMode17(void);
void UI_PanelSlideDown_801E4460(void);
void Shop_Panel17Step2(void);
void Shop_SkillInkCountPanel(void);
void UI_PanelSlideOutOption_801E4540(void);
void UI_PanelSlideLeft_801E4580(void);
/* Returns the save probe's signed byte result; its caller tests it against -1. */
s8   SAVE_AccessFile(u8 port, char* name, s32 mode, s32 size, s32 offset);
u32  func_801EF200(void);
s32  func_801EF27C(s32, s32, u8*);

void func_80164EF8(s32 index, u8* patch, u8* flags, u16* values);

/* Decrement the countdown; on zero run the panel reset and latch g_MenuStep.step. */
static inline void Menu_TickCountdown(void) {
    volatile u8* p   = &D_80148654;
    u8           val = *p - 1;

    *p = val;
    if (val == 0) {
        UI_PanelResetTasks();
        g_MenuStep.step = 1;
    }
}

/* Fill the screen with an opaque black 320x240 tile. */
static inline void Menu_ClearScreenTile(void) {
    TILE* prim = (TILE*)g_GfxPrimCursor;

    SetTile(prim);
    SetSemiTrans(prim, 0);
    prim->w = 320;
    setXY0(prim, 0, 0);
    prim->h = 240;
    setRGB0(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* Counts the cue counter down and steps the shop when it reaches zero. */
#define SHOP_TICK_COUNTDOWN_AND_STEP() \
    p   = &D_80148654;                 \
    val = *p - 1;                      \
    *p  = val;                         \
    if (val == 0) {                    \
        D_80148652 += 1;               \
    }

#endif
