#include "shop_00.h"

/* D_801E52C4 */
GuestCallback g_InnSubStepHandlers[INN_STEP_COUNT] = {
    GUEST_CELL(Menu_InnOpen),       GUEST_CELL(Menu_UpdateInnMenu), GUEST_CELL(Menu_UpdateInnRest),
    GUEST_CELL(SAVE_DispatchState), GUEST_CELL(Menu_InnClose),
};

/* D_801E52D8 */
GuestCallback g_InnMenuStepHandlers[INN_MENU_STATE_COUNT] = {
    GUEST_CELL(Menu_InnMenuHeaderIn),   GUEST_CELL(Menu_InnMenuAskStay), GUEST_CELL(Menu_InnMenuChoiceIn),
    GUEST_CELL(Menu_InnMenuChooseStay), GUEST_CELL(Menu_InnMenuNoMoney), GUEST_CELL(Menu_InnMenuChoiceOut),
};

/* D_801E52F0 */
GuestCallback g_InnRestStepHandlers[INN_REST_STATE_COUNT] = {
    GUEST_CELL(Menu_InnRestFadeOut),    GUEST_CELL(Menu_InnRestWaitFade), GUEST_CELL(Menu_InnRestPlayJingle),
    GUEST_CELL(Menu_InnRestWaitJingle), GUEST_CELL(Menu_InnRestAskSave),  GUEST_CELL(Menu_InnRestWaitSaveAnswer),
    GUEST_CELL(Menu_InnRestEnd),
};

/* D_801E530C */
GuestCallback g_SaveStepHandlers[SAVE_STATE_COUNT] = {
    GUEST_CELL(Menu_SaveBegin),         GUEST_CELL(Menu_SaveWaitCardCheck),
    GUEST_CELL(Menu_SaveCheckCards),    GUEST_CELL(Menu_SavePortTabsIn),
    GUEST_CELL(Menu_SaveChoosePort),    GUEST_CELL(Menu_SaveScanPort),
    GUEST_CELL(Menu_SavePortTabsOut),   GUEST_CELL(Menu_SaveSlotsIn),
    GUEST_CELL(Menu_SaveChooseSlot),    GUEST_CELL(Menu_SaveConfirmOverwrite),
    GUEST_CELL(Menu_SaveOverwriteSlot), GUEST_CELL(Menu_SaveSlotsOut),
    GUEST_CELL(Menu_SaveReportResult),  GUEST_CELL(Menu_SaveConfirmCreate),
    GUEST_CELL(Menu_SaveCreateSlot),    GUEST_CELL(Menu_SaveAskFormat),
    GUEST_CELL(Menu_SaveConfirmFormat), GUEST_CELL(Menu_SaveFormatCard),
    GUEST_CELL(Menu_SaveAskNext),       GUEST_CELL(Menu_SaveWaitMessage),
    GUEST_CELL(Menu_SaveWaitAnswer),
};

/* D_801E5360 */
GuestCallback g_ShopCampRestSubStepHandlers[SHOP_STEP10_COUNT] = {
    GUEST_CELL(Shop_CampRestPauseMusic),  GUEST_CELL(Shop_CampRestRestoreArea), GUEST_CELL(Shop_CampRestPlayJingle),
    GUEST_CELL(Shop_CampRestWaitJingle),  GUEST_CELL(Shop_CampRestWaitFade),    GUEST_CELL(Shop_CampRestDone),
    GUEST_CELL(Shop_CampRestWaitMessage),
};

ShopCampSpawnPos D_801E537C[3][3] = {
    {
     {0x003D0000, 0x000E0000, 0x01000000, 0},
     {0x003E0000, 0x000C0000, 0x01000000, 0},
     {0x003C0000, 0x000C0000, 0x01000000, 0},
     },
    {
     {0x00328000, 0x002C0000, 0x01800000, 0},
     {0x00348000, 0x002B0000, 0x01800000, 0},
     {0x00348000, 0x002D0000, 0x01800000, 0},
     },
    {
     {0x00480000, 0x000E0000, 0x01000000, 0},
     {0x00490000, 0x000C0000, 0x01000000, 0},
     {0x00470000, 0x000C0000, 0x01000000, 0},
     },
};
