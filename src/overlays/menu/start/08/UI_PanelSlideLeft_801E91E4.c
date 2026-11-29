#include "start_08.h"

/* func_801E91E4 */
MATCH void UI_PanelSlideLeft_801E91E4(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < 200) {
        task->pos.vx = 200;
        task->state  = 0;
    }
}
