#include "start_08.h"

/* func_801E8F28 */
MATCH void UI_PanelSlideLeft_801E8F28(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < 92) {
        task->pos.vx = 92;
        task->state  = 0;
    }
}
