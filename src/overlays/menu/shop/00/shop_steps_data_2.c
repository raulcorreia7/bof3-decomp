#include "shop_00.h"

Callback g_MenuScreenStepRoutines[MENU_SCREEN_COUNT] = {
    Menu_SelectScreen, Menu_ScreenStep1, Shop_RunStep2, Menu_RunInn, Menu_ScreenStep1, Menu_RunInoculation, Menu_RunPartySwap, Menu_RunSkillInk, Master_PickQuitter, Shop_RunStep9, Shop_RunStep10,
};

Callback g_ShopStep2StepRoutines[SHOP_STEP2_COUNT] = {
    Shop_RunStep2Sub0, Shop_RunStep2Sub1, Shop_RunStep2Sub2, Shop_RunStep2Sub3, Shop_Step2Step4,
};

Callback g_ShopStep2Sub0StepRoutines[SHOP_STEP2_SUB0_COUNT] = {
    Shop_Step2Sub0Step0,
    Shop_Step2Sub0Step1,
};

Callback g_ShopStep2Sub1StepRoutines[SHOP_STEP2_SUB1_COUNT] = {
    func_801D12FC,
};

Callback g_ShopStep2Sub2StepRoutines[SHOP_STEP2_SUB2_COUNT] = {
    Shop_Step2Sub2Step0, Shop_Step2Sub2Step1, Shop_Step2Sub2Step2, Shop_Step2Sub2Step3, Shop_Step2Sub2Step4, Shop_Step2Sub2Step5, Shop_Step2Sub2Step6, Shop_Step2Sub2Step7,
};

Callback g_ShopStep2Sub3StepRoutines[SHOP_STEP2_SUB3_COUNT] = {
    Shop_Step2Sub3Step0, Shop_Step2Sub3Step1, Shop_Step2Sub3Step2, Shop_Step2Sub3Step3, Shop_Step2Sub3Step4,
};

Callback g_ShopStep8StepRoutines[SHOP_STEP8_COUNT] = {
    Shop_Step8Step0,
    Shop_Step8Step1,
    Shop_RunStep8Sub2,
    Shop_Step8Step3,
};
