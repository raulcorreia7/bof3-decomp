#include "shop_00.h"

/* D_801E5144 */
GuestCallback g_MenuScreenStepHandlers[MENU_SCREEN_COUNT] = {
    GUEST_CELL(Menu_SelectScreen),    GUEST_CELL(Menu_ScreenStep1),    GUEST_CELL(Shop_RunScreen),
    GUEST_CELL(Menu_UpdateInn),       GUEST_CELL(Menu_ScreenStep1),    GUEST_CELL(Menu_UpdateInoculation),
    GUEST_CELL(Menu_UpdatePartySwap), GUEST_CELL(Menu_UpdateSkillInk), GUEST_CELL(Master_PickQuitter),
    GUEST_CELL(Shop_UpdateStep9),     GUEST_CELL(Shop_UpdateCampRest),
};

/* D_801E5170 */
GuestCallback g_ShopScreenStepHandlers[SHOP_STEP2_COUNT] = {
    GUEST_CELL(Shop_RunOpen), GUEST_CELL(Shop_RunCommandChoice), GUEST_CELL(Shop_RunBuy),
    GUEST_CELL(Shop_RunSell), GUEST_CELL(Shop_WaitClose),
};

/* D_801E5184 */
GuestCallback g_ShopOpenStepHandlers[SHOP_STEP2_SUB0_COUNT] = {
    GUEST_CELL(Shop_OpenSlideIn),
    GUEST_CELL(Shop_OpenWait),
};

/* D_801E518C */
GuestCallback g_ShopCommandChoiceStepHandlers[SHOP_STEP2_SUB1_COUNT] = {
    GUEST_CELL(func_801D12FC),
};

/* D_801E5190 */
GuestCallback g_ShopBuyStepHandlers[SHOP_STEP2_SUB2_COUNT] = {
    GUEST_CELL(Shop_BuyOpen),    GUEST_CELL(Shop_BuyChooseItem),   GUEST_CELL(Shop_BuyChooseCount),
    GUEST_CELL(Shop_BuyConfirm), GUEST_CELL(Shop_BuyAskEquip),     GUEST_CELL(Shop_BuyChooseMember),
    GUEST_CELL(Shop_BuyEquip),   GUEST_CELL(Shop_BuyEquipMessage),
};

/* D_801E51B0 */
GuestCallback g_ShopSellStepHandlers[SHOP_STEP2_SUB3_COUNT] = {
    GUEST_CELL(Shop_SellOpen),    GUEST_CELL(Shop_SellChooseItem), GUEST_CELL(Shop_SellChooseCount),
    GUEST_CELL(Shop_SellConfirm), GUEST_CELL(Shop_SellEnd),
};

/* D_801E51C4 */
GuestCallback g_ShopSellOnlyStepHandlers[SHOP_STEP8_COUNT] = {
    GUEST_CELL(Shop_SellOnlyOpen),
    GUEST_CELL(Shop_SellOnlySlideIn),
    GUEST_CELL(Shop_RunSellOnlySell),
    GUEST_CELL(Shop_SellOnlyClose),
};
