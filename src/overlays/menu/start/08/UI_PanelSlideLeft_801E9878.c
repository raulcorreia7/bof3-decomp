#include "start_08.h"

/* func_801E9878 */
MATCH void UI_PanelSlideLeft_801E9878(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx <= -180) {
        task->pos.vx = -180;
        task->state  = 0;
    }
}
