#include "start_08.h"

/* func_801E9304 */
MATCH void Menu_CampIconsPanel(void) {
    g_MenuStartCampIconsStepRoutines[g_UIPanelCurrent->state]();
    Menu_DrawCampIcons();
}
