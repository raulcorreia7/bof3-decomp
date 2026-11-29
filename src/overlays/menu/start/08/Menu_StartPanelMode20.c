#include "start_08.h"

/* func_801EAEC4 */
MATCH void Menu_StartPanelMode20(void) {
    g_MenuStartPanel20StepRoutines[g_UIPanelCurrent->state]();
    func_801EAF98(g_UIPanelCurrent);
}
