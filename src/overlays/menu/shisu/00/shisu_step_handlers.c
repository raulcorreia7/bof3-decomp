#include "shisu_00.h"

/* D_801D96DC */
GuestCallback g_ShisuStepHandlers[5]          = {GUEST_CELL(Shisu_Begin), GUEST_CELL(Menu_UpdateShisuStep1),
                                                 GUEST_CELL(Menu_UpdateShisuStep2), GUEST_CELL(Menu_UpdateShisuStep3),
                                                 GUEST_CELL(Shisu_End)};
/* D_801D96F0 */
GuestCallback g_ShisuStep1SubStepHandlers[2]  = {GUEST_CELL(Shisu_FadeInStart), GUEST_CELL(Shisu_FadeInWait)};
/* D_801D96F8 */
GuestCallback g_ShisuStep3SubStepHandlers[2]  = {GUEST_CELL(Shisu_FadeOutStart), GUEST_CELL(Shisu_FadeOutWait)};
/* D_801D9700 */
GuestCallback g_ShisuStep2SubStepHandlers[3]  = {GUEST_CELL(Shisu_RunCommandMenu), GUEST_CELL(Shisu_RunIngredientMenu),
                                                 GUEST_CELL(Menu_RunShisuStep2Sub2)};
/* D_801D970C */
GuestCallback g_ShisuStep2Sub2StepHandlers[5] = {GUEST_CELL(Menu_SetState), GUEST_CELL(func_801D1910),
                                                 GUEST_CELL(Shisu_StartColorFade), GUEST_CELL(func_801D1A20),
                                                 GUEST_CELL(Shisu_StepColorFade)};
/* D_801D9720 */
GuestCallback g_ShisuBaseModeHandlers[5]      = {GUEST_CELL(Menu_DoNothing), GUEST_CELL(Shisu_TurnBaseRight),
                                                 GUEST_CELL(Shisu_TurnBaseStep), GUEST_CELL(Shisu_DropBase),
                                                 GUEST_CELL(Shisu_BaseHold)};
/* D_801D9734 */
GuestCallback g_ShisuToppingModeHandlers[6] = {GUEST_CELL(Menu_DoNothing_801D2DE4), GUEST_CELL(Shisu_TurnToppingLeft),
                                               GUEST_CELL(Shisu_TurnToppingStep),   GUEST_CELL(Shisu_ToppingFall),
                                               GUEST_CELL(Shisu_ToppingHold),       GUEST_CELL(Shisu_TurnToppingRight)};
/* D_801D974C */
GuestCallback g_ShisuTaskStepHandlers[4]    = {GUEST_CELL(UI_CursorDrawPanel), GUEST_CELL(Menu_UpdateShisuTask1),
                                               GUEST_CELL(Shisu_UpdateCommandPanel), GUEST_CELL(Menu_UpdateShisuTask3)};
/* D_801D975C */
GuestCallback g_ShisuTask1StepHandlers[3] = {GUEST_CELL(Menu_DoNothing_801D2FE0), GUEST_CELL(Shisu_Task1PanelSlideOut),
                                             GUEST_CELL(Shisu_Task1PanelSlideIn)};
/* D_801D9768 */
GuestCallback g_ShisuTask2StepHandlers[3] = {GUEST_CELL(Menu_DoNothing_801D2FE0), GUEST_CELL(Shisu_Task2PanelSlideOut),
                                             GUEST_CELL(Menu_AdvancePanelY)};

/* D_801D9774 */
GuestCallback g_ShisuTask3StepHandlers[3] = {GUEST_CELL(Menu_DoNothing_801D2FE0), GUEST_CELL(func_801D32A0),
                                             GUEST_CELL(Shisu_Task3PanelSetPosX)};
