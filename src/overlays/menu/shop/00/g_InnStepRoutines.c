#include "shop_00.h"

Callback g_InnStepRoutines[INN_STEP_COUNT] = {
    Menu_InnStep0, Menu_RunInnMenu, Menu_RunInnRest, SAVE_DispatchState, Menu_InnStep4,
};

Callback g_InnMenuStepRoutines[INN_MENU_STATE_COUNT] = {
    Menu_InnMenuStep0, Menu_InnMenuStep1, Menu_InnMenuStep2, Menu_InnMenuStep3, Menu_InnMenuStep4, Menu_InnMenuStep5,
};

Callback g_InnRestStepRoutines[INN_REST_STATE_COUNT] = {
    Menu_InnRestStep0, Menu_InnRestStep1, Menu_InnRestStep2, Menu_InnRestStep3, Menu_InnRestStep4, Menu_InnRestStep5, Menu_InnRestStep6,
};

Callback g_SaveStepRoutines[SAVE_STATE_COUNT] = {
    Menu_SaveStep0,  Menu_SaveStep1,  Menu_SaveStep2,  Menu_SaveStep3,  Menu_SaveStep4,  Menu_SaveStep5,  Menu_SaveStep6,  Menu_SaveStep7,  Menu_SaveStep8,  Menu_SaveStep9,  Menu_SaveStep10,
    Menu_SaveStep11, Menu_SaveStep12, Menu_SaveStep13, Menu_SaveStep14, Menu_SaveStep15, Menu_SaveStep16, Menu_SaveStep17, Menu_SaveStep18, Menu_SaveStep19, Menu_SaveStep20,
};

Callback g_ShopStep10StepRoutines[SHOP_STEP10_COUNT] = {
    Shop_Step10Step0, Shop_Step10Step1, Shop_Step10Step2, Shop_Step10Step3, Shop_Step10Step4, Shop_Step10Step5, Shop_Step10Step6,
};

s32 D_801E537C[1] = {0x003D0000};
s32 D_801E5380[1] = {0x000E0000};
