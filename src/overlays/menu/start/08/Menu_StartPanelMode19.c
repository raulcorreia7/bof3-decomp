#include "start_08.h"

/* func_801EA940 */
MATCH void Menu_StartPanelMode19(void) {
    g_MenuStartPanel19StepRoutines[g_UIPanelCurrent->state]();
    func_801EAA14(g_UIPanelCurrent);
}
