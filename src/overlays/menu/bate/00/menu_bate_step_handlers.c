#include "bate_00.h"

void Menu_BateStep0(void);
/* func_801D0E04 */
void Menu_ResetPanels(void);
void Menu_UpdateBateStep2(void);
void Menu_RunBateStep3(void);

Callback g_MenuBateStepHandlers[MENU_BATE_STEP_COUNT] = {Menu_BateStep0, Menu_ResetPanels, Menu_UpdateBateStep2, Menu_RunBateStep3};

s8 D_801D86F0[16] = {87, 104, 101, 108, 112, 0, 0, 0, 66, 101, 121, 100, 0, 0, 0, 0};

Callback g_MenuBateStep2SubStepHandlers[3]  = {Menu_UpdateBateStep2Sub0, Menu_UpdateBateStep2Sub1, Menu_RunBateStep2Sub2};
Callback g_MenuBateStep2Sub0StepHandlers[3] = {Menu_StartFadeIn, func_801D0EE4, func_801D0F70};
Callback g_MenuBateStep2Sub1StepHandlers[2] = {func_801D1044, Menu_BateEquipChooseItem};
