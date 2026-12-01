#include "bate_00.h"

void Menu_BateStep0(void);
/* func_801D0E04 */
void Menu_ResetPanels(void);
void Menu_RunBateStep2(void);
void Menu_RunBateStep3(void);

Callback g_MenuBateStepHandlers[MENU_BATE_STEP_COUNT] = {Menu_BateStep0, Menu_ResetPanels, Menu_RunBateStep2, Menu_RunBateStep3};
