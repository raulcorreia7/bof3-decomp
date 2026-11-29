#include "start_08.h"

/* func_801EA7EC */
MATCH void Menu_EquipChoicePanel(void) {
    g_MenuStartPanel18StepRoutines[g_UIPanelCurrent->state]();
    Menu_DrawEquipChoiceWindow(g_UIPanelCurrent);
}
