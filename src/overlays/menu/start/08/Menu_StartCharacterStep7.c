#include "start_08.h"

/* func_801E9040 */
MATCH void Menu_StartCharacterStep7(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx <= -0x12C) {
        task->pos.vx = -0x12C;
        task->state  = 0;
    }
}
