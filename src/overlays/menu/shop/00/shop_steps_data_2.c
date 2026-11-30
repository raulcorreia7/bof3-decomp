#include "shop_00.h"

Callback g_MenuScreenStepRoutines[MENU_SCREEN_COUNT] = {
    Menu_SelectScreen, Menu_ScreenStep1, Shop_RunScreen, Menu_RunInn, Menu_ScreenStep1, Menu_RunInoculation, Menu_RunPartySwap, Menu_RunSkillInk, Master_PickQuitter, Shop_RunStep9, Shop_RunCampRest,
};

Callback g_ShopScreenStepRoutines[SHOP_STEP2_COUNT] = {
    Shop_RunOpen, Shop_RunCommandChoice, Shop_RunBuy, Shop_RunSell, Shop_WaitClose,
};

Callback g_ShopOpenStepRoutines[SHOP_STEP2_SUB0_COUNT] = {
    Shop_OpenSlideIn,
    Shop_OpenWait,
};

Callback g_ShopCommandChoiceStepRoutines[SHOP_STEP2_SUB1_COUNT] = {
    func_801D12FC,
};

Callback g_ShopBuyStepRoutines[SHOP_STEP2_SUB2_COUNT] = {
    Shop_BuyOpen, Shop_BuyChooseItem, Shop_BuyChooseCount, Shop_BuyConfirm, Shop_BuyAskEquip, Shop_BuyChooseMember, Shop_BuyEquip, Shop_BuyEquipMessage,
};

Callback g_ShopSellStepRoutines[SHOP_STEP2_SUB3_COUNT] = {
    Shop_SellOpen, Shop_SellChooseItem, Shop_SellChooseCount, Shop_SellConfirm, Shop_SellEnd,
};

Callback g_ShopSellOnlyStepRoutines[SHOP_STEP8_COUNT] = {
    Shop_SellOnlyOpen,
    Shop_SellOnlySlideIn,
    Shop_RunSellOnlySell,
    Shop_SellOnlyClose,
};
