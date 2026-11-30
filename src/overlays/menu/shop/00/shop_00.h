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
    SAVE_WAIT_OVERWRITE = 20,
    SAVE_WAIT_FORMAT    = 21,
    SAVE_WAIT_CREATE    = 22,
    SAVE_WAIT_PROBE     = 23,
    SAVE_WAIT_SCAN      = 25,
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
/* D_8018E990 */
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
/* D_801D0CE8 */
extern char        g_MenuCurrentValueFormat[];
/* D_801D0CF0 */
extern char        g_MenuMaxValueFormat[];
/* D_801D0CF8 */
extern char        g_MenuExperienceFormat[];
/* D_801D0CFC */
extern char        g_MenuExperienceBlank[];
extern char        g_MenuZennyFormat[];
/* D_801D0D0C */
extern char        g_MenuClockFormat[];
extern char        g_SaveSlotLevelFormat[];
extern char        g_SaveSlotTimeFormat[];
extern char        g_SaveSlotTimeColon[];
/* D_801D0E58 */
extern char        g_SaveCardPortLabelFirst[];
/* D_801D0E5C */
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

/* D_801E5144 */
extern Callback    g_MenuScreenStepHandlers[MENU_SCREEN_COUNT];
/* D_801E5170 */
extern Callback    g_ShopScreenStepHandlers[SHOP_STEP2_COUNT];
/* D_801E5184 */
extern Callback    g_ShopOpenStepHandlers[SHOP_STEP2_SUB0_COUNT];
/* D_801E518C */
extern Callback    g_ShopCommandChoiceStepHandlers[SHOP_STEP2_SUB1_COUNT];
/* D_801E5190 */
extern Callback    g_ShopBuyStepHandlers[SHOP_STEP2_SUB2_COUNT];
/* D_801E51B0 */
extern Callback    g_ShopSellStepHandlers[SHOP_STEP2_SUB3_COUNT];
/* D_801E51C4 */
extern Callback    g_ShopSellOnlyStepHandlers[SHOP_STEP8_COUNT];
/* D_801E51D4 */
extern Callback    g_ShopSellOnlySellStepHandlers[SHOP_STEP8_SUB2_COUNT];
extern u8          D_801E51E8[0xDC];
/* D_801E52C4 */
extern Callback    g_InnStepHandlers[INN_STEP_COUNT];
/* D_801E52D8 */
extern Callback    g_InnMenuStepHandlers[INN_MENU_STATE_COUNT];
/* D_801E52F0 */
extern Callback    g_InnRestStepHandlers[INN_REST_STATE_COUNT];
/* D_801E530C */
extern Callback    g_SaveStepHandlers[SAVE_STATE_COUNT];
/* D_801E5360 */
extern Callback    g_ShopCampRestStepHandlers[SHOP_STEP10_COUNT];
extern s32         D_801E537C[];
extern s32         D_801E5380[];
extern s32         D_801E5384[];
extern const char* D_801E5434[];
/* D_801E545C */
extern Callback    g_InoculationStepHandlers[INOCULATION_STEP_COUNT];
extern u8          D_801E547C[];
extern u8          g_MenuCaptionRight[];
extern u8          g_MenuClockCaption[];
extern u8          g_MenuCommandFrame[];
extern u8          g_MenuCommandFrameSelected[];
/* D_801E5638 */
extern u8          g_MenuListTab2OffSprites[0xC];
/* D_801E5650 */
extern u8          g_MenuListTab2OnSprites[0xC];
extern char        g_MenuInventoryCountFormat[];
/* D_801E5668 */
extern u8          g_MenuListTab1OffSprites[0xC];
/* D_801E5674 */
extern u8          g_MenuListTab1OnSprites[0xC];
extern u8          D_801E5680[];
extern u8          D_801E5814[];
extern u8          D_801E581C[];
extern u8          g_MenuLabelAgility[];
/* D_801E5834 */
extern u8          g_MenuEquipRowIcons[];
/* D_801E583C */
extern u8          g_MenuLabelEquip[];
extern u8          D_801E5844[];
extern u8          D_801E5848[];
extern u8          g_MenuPortraitAtlas[];
extern u8          D_801E5880[];
extern u8          g_MenuCaptionIcon[];
extern u8          g_MenuClockColon[];
extern u8*         g_MenuCommandLabels[];
extern u8          g_MenuCommandRows[][5];
/* D_801E5B7C */
extern u8*         g_MenuAbilityListNames[4];
extern u8          D_801E5BC8[];
/* D_801E5BEC */
extern Callback    g_PartySwapStepHandlers[PARTY_SWAP_STEP_COUNT];
/* D_801E5BFC */
extern Callback    g_PartySwapOpenStepHandlers[PARTY_SWAP_SUB0_COUNT];
/* D_801E5C08 */
extern Callback    g_PartySwapReplaceStepHandlers[PARTY_SWAP_SUB3_COUNT];

typedef VECTOR BoatPartyPos;

extern BoatPartyPos g_ShopBoatPartyPositions[PARTY_SLOT_COUNT];
extern Pos2         g_ShopFacingSteps[8];
extern u8           D_801E5C68[];
extern u8           D_801E5C70[];
extern u8           D_801E5C78[];
extern u8           D_801E5C84[];
extern u8           D_801E5C90[];
extern u8           D_801E5CA8[];
extern u8           D_801E5CB4[];
extern u8           D_801E5CC0[];
extern u8           D_801E5CCC[];
extern u8           D_801E5CD8[];
/* D_801E5CE8 */
extern Callback     g_SkillInkStepHandlers[SKILL_INK_STEP_COUNT];
/* D_801E5CFC */
extern Callback     g_SkillInkSub2StepHandlers[SKILL_INK_SUB2_COUNT];
/* D_801E5D10 */
extern Callback     g_SkillInkSub3StepHandlers[SKILL_INK_SUB3_COUNT];
extern u8           D_801E5D1C[];
/* D_801E5D2C */
extern Callback     g_AbilityStockCommands[];
extern u8           D_801E5D38[];
/* D_801E5D3C */
extern Callback     g_ShopStep9StepHandlers[SHOP_STEP9_COUNT];
/* D_801E5D48 */
extern Callback     g_ShopStep9Sub0StepHandlers[SHOP_STEP9_SUB0_COUNT];
/* D_801E5D50 */
extern Callback     g_ShopStep9Sub1StepHandlers[SHOP_STEP9_SUB1_COUNT];
/* D_801E5D5C */
extern Callback     g_ShopStep9Sub2StepHandlers[SHOP_STEP9_SUB2_COUNT];
/* D_801E5D68 */
extern Callback     g_ShopPanelModeHandlers[SHOP_MODE_COUNT];
extern void (*g_ShopMessageStepHandlers[SHOP_PANEL0_STATE_COUNT])();
/* D_801E5DC0 */
extern Callback           g_ShopCommandsStepHandlers[SHOP_PANEL2_STATE_COUNT];
/* D_801E5DCC */
extern Callback           g_ShopZennyStepHandlers[SHOP_PANEL1_STATE_COUNT];
extern u16                D_801E5DD8[];
/* D_801E5DDC */
extern Callback           g_ShopEquipStatStepHandlers[SHOP_PANEL5_STATE_COUNT];
/* D_801E5DF0 */
extern Callback           g_ShopEquipmentStepHandlers[SHOP_PANEL6_STATE_COUNT];
/* D_801E5DFC */
extern Callback           g_ShopItemsStepHandlers[SHOP_PANEL7_STATE_COUNT];
extern u8                 D_801E5E0C[];
extern u8                 D_801E5E1C[];
/* D_801E5E2C */
extern Callback           g_ShopInventoryStepHandlers[SHOP_PANEL9_STATE_COUNT];
extern u8                 D_801E5E38[];
/* D_801E5E48 */
extern Callback           g_ShopAbilityStockStepHandlers[SHOP_PANEL11_STATE_COUNT];
/* D_801E5E5C */
extern Callback           g_ShopSkillListStepHandlers[SHOP_PANEL12_STATE_COUNT];
/* D_801E5E70 */
extern Callback           g_ShopCharacterStepHandlers[SHOP_PANEL13_STATE_COUNT];
extern u8                 D_801E5E7C[];
extern u8                 D_801E5EA0[];
extern u8                 D_801E5EAC[];
extern u32                D_801E5EFC[];
extern u8                 D_801E5F0C;
extern u8                 D_801E5F0D[];
/* D_801E5F14 */
extern Callback           g_ShopPanel15StepHandlers[SHOP_PANEL15_STATE_COUNT];
/* D_801E5F24 */
extern Callback           g_ShopCueStepHandlers[SHOP_PANEL16_STATE_COUNT];
/* D_801E5F30 */
extern Callback           g_ShopPanel17StepHandlers[SHOP_PANEL17_STATE_COUNT];
/* D_801E5F3C */
extern Callback           g_ShopSkillInkCountStepHandlers[SHOP_PANEL18_STATE_COUNT];
extern u32                D_801E5F48[3];
extern u32                D_801E5F54[3];
extern char               D_801E5F60[];
extern u32                D_801E5F68;
extern u8*                D_801E5FC0[];
extern MenuPortraitSprite g_ShopPortraitAtlas[12];
extern u8                 D_801E603C;
extern u8                 D_801E6040;
/* D_801E6044 */
extern s8                 g_ShopStockIndex;
/* D_801E6048 */
extern u8                 g_ShopItemCategory;
/* D_801E604C */
extern u8                 g_ShopItemId;
/* D_801E6050 */
extern u8                 g_ShopItemCount;
extern u8                 D_801E6054;
extern u8                 D_801E6058;
/* D_801E605C */
extern s32                g_ShopItemCountMax;
/* D_801E6060 */
extern s32                g_ShopItemPrice;
/* D_801E6064 */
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
/* func_801AF494 */
/* func_801AF930; sig-kept: the retail callers narrow x and y to s16 and pass the ability record. */
void UI_ListDrawAbilityRow(s16 x, s16 y, u8 shade, u8 element, volatile Ability* ability, u8 cost, u8 flags);
void Menu_DispatchScreen(void);
/* func_801D0EDC */
void Menu_SelectScreen(void);
/* func_801D1000 */
void Menu_ScreenStep1(void);
/* func_801D10E4 */
void Shop_RunScreen(void);
/* func_801D1120 */
void Shop_RunOpen(void);
/* func_801D115C */
void Shop_OpenSlideIn(void);
/* func_801D1254 */
void Shop_OpenWait(void);
/* func_801D12C0 */
void Shop_RunCommandChoice(void);
/* func_801D14B0 */
void Shop_RunBuy(void);
/* func_801D14EC */
void Shop_BuyOpen(void);
/* func_801D163C */
void Shop_BuyChooseItem(void);
/* func_801D1A90 */
void Shop_BuyChooseCount(void);
/* func_801D1D60 */
void Shop_BuyConfirm(void);
/* func_801D1F74 */
void Shop_BuyAskEquip(void);
/* func_801D20D0 */
void Shop_BuyChooseMember(void);
/* func_801D23E4 */
void Shop_BuyEquip(void);
/* func_801D26A8 */
void Shop_BuyEquipMessage(void);
/* func_801D27EC */
void Shop_RunSell(void);
/* func_801D2828 */
void Shop_SellOpen(void);
/* func_801D28D0 */
void Shop_SellChooseItem(void);
/* func_801D2D64 */
void Shop_SellChooseCount(void);
/* func_801D3014 */
void Shop_SellConfirm(void);
/* func_801D3280 */
void Shop_SellEnd(void);
/* func_801D32C0 */
void Shop_WaitClose(void);
/* func_801D334C */
void Shop_SellOnlyOpen(void);
/* func_801D349C */
void Shop_SellOnlySlideIn(void);
/* func_801D34F0 */
void Shop_RunSellOnlySell(void);
/* func_801D352C */
void Shop_SellOnlyClose(void);
void func_801D3560(u16* result_code);
s32  Shop_ApplyPercent(s32 value, s32 percent);
u32  Shop_GetSellPrice(ItemCategory category, s32 item_id, s32 antique_shop);
void func_801D3710(void);
/* func_801D3828 */
void Shop_Equip(u8 character_id, u8 slot, u8 item_id);
/* func_801D39BC */
void Menu_RunInn(void);
/* func_801D39F8 */
void Menu_InnOpen(void);
/* func_801D3AA8 */
void Menu_RunInnMenu(void);
/* func_801D3AE4 */
void Menu_InnMenuHeaderIn(void);
/* func_801D3B98 */
void Menu_InnMenuAskStay(void);
/* func_801D3C9C */
void Menu_InnMenuChoiceIn(void);
/* func_801D3D84 */
void Menu_InnMenuChooseStay(void);
/* func_801D3FD4 */
void Menu_InnMenuNoMoney(void);
/* func_801D408C */
void Menu_InnMenuChoiceOut(void);
/* func_801D41B0 */
void Menu_RunInnRest(void);
/* func_801D41EC */
void Menu_InnRestFadeOut(void);
/* func_801D430C */
void Menu_InnRestWaitFade(void);
/* func_801D43A4 */
void Menu_InnRestPlayJingle(void);
/* func_801D43F0 */
void Menu_InnRestWaitJingle(void);
/* func_801D446C */
void Menu_InnRestAskSave(void);
/* func_801D456C */
void Menu_InnRestWaitSaveAnswer(void);
/* func_801D4614 */
void Menu_InnRestEnd(void);
void SAVE_DispatchState(void);
/* func_801D46E0 */
void Menu_SaveBegin(void);
/* func_801D472C */
void Menu_SaveWaitProbe(void);
/* func_801D47AC */
void Menu_SaveProbeCards(void);
/* func_801D4970 */
void Menu_SavePortTabsIn(void);
/* func_801D4A3C */
void Menu_SaveChoosePort(void);
/* func_801D4BBC */
void Menu_SaveScanPort(void);
/* func_801D4CF0 */
void Menu_SavePortTabsOut(void);
/* func_801D4DB4 */
void Menu_SaveSlotsIn(void);
/* func_801D4E74 */
void Menu_SaveChooseSlot(void);
/* func_801D50C0 */
void Menu_SaveConfirmOverwrite(void);
/* func_801D51B8 */
void Menu_SaveOverwriteSlot(void);
/* func_801D5390 */
void Menu_SaveSlotsOut(void);
/* func_801D543C */
void Menu_SaveReportResult(void);
/* func_801D5790 */
void Menu_SaveConfirmCreate(void);
/* func_801D5894 */
void Menu_SaveCreateSlot(void);
/* func_801D5AD0 */
void Menu_SaveAskFormat(void);
/* func_801D5BB0 */
void Menu_SaveConfirmFormat(void);
/* func_801D5CB0 */
void Menu_SaveFormatCard(void);
/* func_801D5D98 */
void Menu_SaveAskNext(void);
/* func_801D5E88 */
void Menu_SaveWaitMessage(void);
/* func_801D6018 */
void Menu_SaveWaitAnswer(void);
/* func_801D60B0 */
void Menu_InnClose(void);
/* func_801D6184 */
void Shop_RunCampRest(void);
/* func_801D61C0 */
void Shop_CampRestPauseMusic(void);
/* func_801D62DC */
void Shop_CampRestRestoreArea(void);
/* func_801D65A0 */
void Shop_CampRestPlayJingle(void);
/* func_801D65EC */
void Shop_CampRestWaitJingle(void);
/* func_801D6668 */
void Shop_CampRestWaitFade(void);
/* func_801D66AC */
void Shop_CampRestDone(void);
/* func_801D66C8 */
void Shop_CampRestWaitMessage(void);
s32  func_801D66F8(u8* cursor_byte, s32 palette_index);
/* func_801D68D0 */
void Shop_RestoreParty(s32 reset_slots);
void SAVE_BuildSlotImage(void);
/* func_801D6CE4 */
void Menu_SaveCopySlotRow(u8 slot_index, u8* source_record);
/* func_801D6D6C */
void Menu_InnDrawChoiceWindow(s32 strip_x, s32 strip_y);
/* func_801D6E94 */
void Shop_ClearScreenTile(void);
void func_801D6F00(void);
/* func_801D7080 */
void SAVE_FormatSlot(void);
/* Menu_ClearSaveSlots */
void Menu_ClearSaveSlots(void);
/* func_801D7344 */
void Menu_RunInoculation(void);
/* func_801D7380 */
void Menu_InoculationSlideIn(void);
/* func_801D7444 */
void Menu_InoculationChooseMember(void);
/* func_801D76B8 */
void Menu_InoculationChooseType(void);
/* func_801D7960 */
void Menu_InoculationConfirm(void);
/* func_801D7AE4 */
void Menu_InoculationSlideOut(void);
/* func_801D7B74 */
void Menu_InoculationDoneMessage(void);
/* func_801D7CC8 */
void Menu_InoculationQuitMessage(void);
/* func_801D7D48 */
void Menu_InoculationRefuseMessage(void);
void Menu_SwapBytes(u8* first, u8* second);
/* func_801D7E1C */
void Menu_DrawInoculationWindow(u8 slot, s32 x, s32 y, s32 style, u8 cursor);
/* func_801D8050 */
void Menu_InoculationDrawPanel(s32 panel_x);
/* func_801D81B4 */
u8   Menu_InoculationDrawCursor(u8* cursor_byte, s32 palette_index);
void Menu_DrawCharacterWindow(s32 px, s32 py, u8 character_index, s32 shaded, s32 unused);
void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index);
void Menu_DrawEquipmentPanel(s16 x, s16 y, u8 record_index);
void func_801D8C58(s16 x, s16 y, u8 index, u8 flag);
void Menu_DrawPortrait(s32 sprite_x, s32 sprite_y, s32 atlas_index, s32 shade_mode);
void Menu_DrawCharacterPortrait(u16 sprite_x, u16 sprite_y, u8 atlas_index, u8 shade_mode);
void Menu_DrawTintedLine(s16 line_x0, s16 line_y0, s16 line_x1, s16 line_y1, u8 color_r, u8 color_g, u8 color_b, u8 tpage);
void Menu_DrawIcon(u16 sprite_x, u16 sprite_y, u8 icon_column, u8 shade_mode);
/* func_801DA120 */
void Menu_DrawPanelIcon(u16 icon_x, u16 icon_y, s32 icon_u, s32 icon_v, u16 icon_clut, u8 icon_shade);
void Menu_DrawPlayTimeWindow(u16 panel_x, u16 panel_y);
void Menu_DrawCommandRow(s16 x, s16 y, u8 row, u8 selected, s32 unused);
u16  Item_GetPrice(ItemCategory category, s32 item_id);
s32  Char_GetExpForLevel(s32 character, s32 level);
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
void Menu_DrawRowIcons(u8* entry, s32 palette_index);
void Menu_DrawEquipStatWindow(u16 x, u16 y, u8 character_index, u8 item_type, u8 item_id);
void Menu_DrawWindowFrame(s16 x, s16 y, u8 width, u8 height);
/* func_801DC6FC */
void Menu_DrawInventoryWindow(MenuPanelTask* task);
void SAVE_DrawSlot(u8 index, s32 left, s32 top, SaveSlotRow* slot);
void SAVE_DrawPortTabs(s16 x, s16 y, u32 tab_flags, u8 port, u8 variant);
/* func_801DE188 */
void Menu_RunPartySwap(void);
/* func_801DE1C4 */
void Menu_RunPartySwapOpen(void);
/* func_801DE200 */
void Menu_PartySwapOpenInit(void);
void Menu_StartFadeIn(void);
/* func_801DE40C */
void Menu_PartySwapOpenWait(void);
/* func_801DE45C */
void Menu_PartySwapSlideIn(void);
/* func_801DE4C8 */
void Menu_PickPartyMember(void);
/* func_801DE850 */
void Menu_RunPartySwapReplace(void);
/* func_801DE88C */
void Menu_PartySwapReplaceOpen(void);
/* func_801DE8E8 */
void Menu_PartySwapReplaceWait(void);
/* func_801DE944 */
void Menu_PartySwapReplaceChoose(void);
/* func_801DEE20 */
void Menu_PartySwapReplaceEnd(void);
/* func_801DEE64 */
void Menu_PartySwapSlideRows(void);
void func_801DF00C(s32 panel_x, s32 panel_y);
void Menu_SwapBytes_801DF464(u8* first, u8* second);
/* func_801DF478 */
s32  Menu_PartySwapApply(void);
/* func_801DF6A8 */
void Menu_PartySwapDrawRows(void);
/* func_801DF90C */
void Menu_PartySwapClearScreen(void);
/* func_801DF978 */
void Menu_RunSkillInk(void);
/* func_801DF9B4 */
void Menu_SkillInkOpen(void);
/* func_801DF9EC */
void Menu_SkillInkChooseCommand(void);
/* func_801DFDB8 */
void Menu_RunSkillInkSub2(void);
/* func_801DFDF4 */
void Menu_SkillInkSub2Step0(void);
/* func_801E0028 */
void Menu_SkillInkSub2Step1(void);
/* func_801E006C */
void Menu_SkillInkSub2Step2(void);
/* func_801E032C */
void Menu_SkillInkSub2Step3(void);
/* func_801E05E0 */
void Menu_SkillInkSub2Step4(void);
/* func_801E092C */
void Menu_RunSkillInkSub3(void);
/* func_801E0968 */
void Menu_SkillInkSub3Step0(void);
/* func_801E09F4 */
void Menu_SkillInkSub3Step1(void);
/* func_801E0BAC */
void Menu_SkillInkSub3Step2(void);
/* func_801E0F28 */
void Menu_SkillInkWaitClose(void);
void func_801E0F78(void);
/* func_801E112C */
void Shop_DrawAbilityStock(MenuPanelTask* task);
/* func_801E1710 */
void Shop_DrawSkillList(MenuPanelTask* task);
/* func_801E1B80 */
void Menu_RunAbilityStockSort(s32 cursor_row);
void Menu_SwapBytes_801E1BB8(u8* first, u8* second);
/* func_801E1BCC */
void Menu_PackAbilityStock(void);
/* func_801E1C88 */
void Menu_SortAbilityStockByCostDescending(void);
/* func_801E1D84 */
void Menu_SortAbilityStockByCostAscending(void);
/* func_801E1E80 */
void Shop_DrawSkillInkCount(s16 panel_x, s16 panel_y);
/* func_801E200C */
void Shop_RunStep9(void);
/* func_801E2048 */
void Shop_RunStep9Sub0(void);
/* func_801E2084 */
void Shop_Step9Sub0Step0(void);
/* func_801E20CC */
void Shop_Step9Sub0Step1(void);
/* func_801E2114 */
void Shop_RunStep9Sub1(void);
/* func_801E2150 */
void Shop_Step9Sub1Step0(void);
/* func_801E2474 */
void Shop_Step9Sub1Step1(void);
/* func_801E254C */
void Shop_Step9Sub1Step2(void);
/* func_801E2590 */
void Shop_RunStep9Sub2(void);
/* func_801E25CC */
void Shop_Step9Sub2Step0(void);
/* func_801E2610 */
void Shop_Step9Sub2Step1(void);
/* func_801E262C */
void Shop_Step9Sub2Step2(void);
void func_801E2650(void);
void func_801E2724(void);
/* func_801E27BC */
void Shop_RunPanelMode(void);
void Menu_IdleStep(void);
/* func_801E2808 */
void Menu_MessagePanel(void);
/* func_801E2948 */
void UI_PanelSlideOutTask_801E2948(void);
/* func_801E2988 */
void UI_PanelSlideInTaskTop_801E2988(void);
/* func_801E29C8 */
void Menu_CommandsPanel(void);
/* func_801E2A30 */
void UI_PanelSlideOutTask_801E2A30(void);
/* func_801E2A70 */
void Menu_AdvancePanelY(void);
/* func_801E2AB0 */
void Menu_ZennyPanel(void);
/* func_801E2B14 */
void Shop_ZennyPanelSlideOut(void);
/* func_801E2B54 */
void Menu_AdvancePanelY_801E2B54(void);
/* func_801E2BC4 */
void Menu_CursorFramePanel(void);
/* func_801E2C18 */
void Menu_EquipStatPanel(void);
/* func_801E2C9C */
void Menu_RetreatPanelX_801E2C9C(void);
/* func_801E2CDC */
void UI_PanelSlideRight_801E2CDC(void);
/* func_801E2D1C */
void Shop_EquipStatPanelSlideUp(void);
/* func_801E2D5C */
void Shop_EquipStatPanelSlideToMember(void);
/* func_801E2DB4 */
void Menu_EquipmentPanel(void);
/* func_801E2E30 */
void Menu_RetreatPanelX(void);
/* func_801E2E70 */
void UI_PanelSlideRight_801E2E70(void);
/* func_801E2EB0 */
void Menu_ItemsPanel(void);
void Shop_DrawItems(MenuListPanel* panel);
/* func_801E31C4 */
void UI_PanelSlideOutOption_801E31C4(void);
/* func_801E3204 */
void UI_PanelSlideLeft_801E3204(void);
/* func_801E3244 */
void UI_PanelSlideLeft_801E3244(void);
void func_801E3284(MenuPanelTask* task);
/* func_801E36F8 */
void Shop_PanelMode8(void);
/* func_801E3720 */
void Menu_InventoryPanel(void);
/* func_801E3774 */
void UI_PanelSlideOutOption_801E3774(void);
/* func_801E37B4 */
void UI_PanelSlideLeft_801E37B4(void);
void func_801E37F4(MenuPanelTask* task);
/* func_801E3B7C */
void Shop_PanelMode10(void);
/* func_801E3BA4 */
void Shop_AbilityStockPanel(void);
/* func_801E3BF8 */
void UI_PanelSlideOutOption_801E3BF8(void);
/* func_801E3C38 */
void UI_PanelSlideLeft_801E3C38(void);
/* func_801E3C78 */
void UI_PanelSlideRight_801E3C78(void);
/* func_801E3CB8 */
void UI_PanelSlideLeft(void);
/* func_801E3CF8 */
void Shop_SkillListPanel(void);
/* func_801E3D4C */
void UI_PanelSlideOutOption_801E3D4C(void);
/* func_801E3D8C */
void UI_PanelSlideLeft_801E3D8C(void);
/* func_801E3DCC */
void UI_PanelSlideLeft_801E3DCC(void);
/* func_801E3E0C */
void UI_PanelSlideRight_801E3E0C(void);
/* func_801E3E4C */
void Menu_CharacterPanel(void);
/* func_801E3EB4 */
void Menu_RetreatPanelX_801E3EB4(void);
/* func_801E3EF4 */
void UI_PanelSlideRight_801E3EF4(void);
/* func_801E3F34 */
void Shop_PanelMode14(void);
void func_801E3F5C(MenuPanelTask* panel);
/* func_801E4224 */
void Shop_PanelMode15(void);
/* func_801E4278 */
void Shop_Panel15Step1(void);
/* func_801E42B8 */
void UI_PanelSlideRight_801E42B8(void);
/* func_801E42F8 */
void UI_PanelSlideLeft_801E42F8(void);
/* func_801E4338 */
void Shop_CuePanel(void);
/* func_801E438C */
void UI_PanelSlideOutOption_801E438C(void);
/* func_801E43CC */
void UI_PanelSlideLeft_801E43CC(void);
/* func_801E440C */
void Shop_PanelMode17(void);
/* func_801E4460 */
void UI_PanelSlideDown_801E4460(void);
/* func_801E44A0 */
void Shop_Panel17Step2(void);
/* func_801E44E0 */
void Shop_SkillInkCountPanel(void);
/* func_801E4540 */
void UI_PanelSlideOutOption_801E4540(void);
/* func_801E4580 */
void UI_PanelSlideLeft_801E4580(void);
void func_801E45C0(MenuPanelTask* task);
/* func_801E4C2C */
s32  Shop_IsTypeEnabled(s32 item_class);
bool Party_HasSkill(s32 item_id);
/* func_801E4DF4 */
void Menu_DrawCuePanel(MenuPanelTask* panel_task);
/* func_801E4E9C */
void Shop_DrawPortraitPanel(MenuPanelTask* panel_task);
/* func_801E4FC8 */
void Shop_DrawPortraitSprite(s32 sprite_x, s32 sprite_y, u8 atlas_index, s32 shade_mode);
/* Returns the save probe's signed byte result; its caller tests it against -1. */
s8   SAVE_AccessFile(u8 port, char* name, s32 mode, s32 size, s32 offset);
u32  func_801EF200(void);
s32  func_801EF27C(s32, s32, u8*);

/* Decrement the countdown; on zero run the panel reset and latch g_MenuStep.step. */
static inline void MenuTickCountdown(void) {
    volatile u8* p   = &D_80148654;
    u8           val = *p - 1;

    *p = val;
    if (val == 0) {
        UI_PanelResetTasks();
        g_MenuStep.step = 1;
    }
}

/* Fill the screen with an opaque black 320x240 tile. */
static inline void MenuClearScreenTile(void) {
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

/* The panel cells this unit gives a role: each names the panel record it reads. */
#define PANEL_MEMBER_ORDER(panel)  ((panel).v.work[2])
#define PANEL_SALE_CATEGORY(panel) ((panel).v.work[2])
#define PANEL_SKILL_MEMBER(panel)  ((panel).v.work[2])
#define PANEL_SALE_ITEM(panel)     ((panel).v.work[3])
#define PANEL_SALE_COUNT(panel)    ((panel).v.work[4])

#endif
