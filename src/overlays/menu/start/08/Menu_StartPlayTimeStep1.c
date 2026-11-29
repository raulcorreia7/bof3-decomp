#include "start_08.h"

/* func_801E9284 */
MATCH void Menu_StartPlayTimeStep1(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < -0x64) {
        task->pos.vx = -0x64;
        task->state  = 0;
    }
}
