#include "shisu_00.h"

Callback g_ShisuStepHandlers[5]          = {Shisu_Begin, Menu_UpdateShisuStep1, Menu_UpdateShisuStep2, Menu_UpdateShisuStep3, Shisu_End};
Callback g_ShisuStep1SubStepHandlers[2]  = {Shisu_FadeInStart, Shisu_FadeInWait};
Callback g_ShisuStep3SubStepHandlers[2]  = {Shisu_FadeOutStart, Shisu_FadeOutWait};
Callback g_ShisuStep2SubStepHandlers[3]  = {Shisu_RunCommandMenu, Shisu_RunIngredientMenu, Menu_RunShisuStep2Sub2};
Callback g_ShisuStep2Sub2StepHandlers[5] = {Menu_SetState, func_801D1910, Shisu_StartColorFade, func_801D1A20, Shisu_StepColorFade};
Callback g_ShisuBaseModeHandlers[5]      = {Menu_DoNothing, Shisu_TurnBaseRight, Shisu_TurnBaseStep, Shisu_DropBase, Shisu_BaseHold};
Callback g_ShisuToppingModeHandlers[6]   = {Menu_DoNothing_801D2DE4, Shisu_TurnToppingLeft, Shisu_TurnToppingStep, Shisu_ToppingFall, Shisu_ToppingHold, Shisu_TurnToppingRight};
Callback g_ShisuTaskStepHandlers[4]      = {UI_CursorDrawPanel, Menu_UpdateShisuTask1, Shisu_UpdateCommandPanel, Menu_UpdateShisuTask3};
Callback g_ShisuTask1StepHandlers[3]     = {Menu_DoNothing_801D2FE0, UI_PanelSlideOutTask_801D30E4, UI_PanelSlideInTaskTop_801D3124};
Callback g_ShisuTask2StepHandlers[3]     = {Menu_DoNothing_801D2FE0, UI_PanelSlideOutTask_801D31CC, Menu_AdvancePanelY};

Callback g_ShisuTask3StepHandlers[3] = {Menu_DoNothing_801D2FE0, func_801D32A0, UI_PanelSetPosX_801D32E0};
