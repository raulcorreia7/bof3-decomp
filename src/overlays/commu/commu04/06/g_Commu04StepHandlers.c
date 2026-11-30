#include "commu04_06.h"

void Fairy_EndCommuScene(void);
void Fairy_RunCopyShopSteps(void);
void Fairy_AskCopyItem(void);
void Fairy_OpenCopyItemPanel(void);
void Fairy_PickCopyItem(void);
void Fairy_CloseCopyItemPanel(void);
void Fairy_ConfirmCopyItem(void);
void Fairy_StartCopyJob(void);
void Fairy_AskChooseOtherItem(void);

Callback  g_Commu04StepHandlers[2]      = {Fairy_RunCopyShopSteps, Fairy_EndCommuScene};
Callback  g_Commu04Step0StepHandlers[7] = {Fairy_AskCopyItem,     Fairy_OpenCopyItemPanel, Fairy_PickCopyItem,      Fairy_CloseCopyItemPanel,
                                           Fairy_ConfirmCopyItem, Fairy_StartCopyJob,      Fairy_AskChooseOtherItem};
static u8 s_gap_801D1774[4]             = {0x00, 0x00, 0x00, 0x00};
