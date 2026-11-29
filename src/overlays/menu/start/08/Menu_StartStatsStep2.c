#include "start_08.h"

/* func_801E9788 */
MATCH void Menu_StartStatsStep2(void) {
    MenuPanelTask* task;
    u16            next;

    task         = g_UIPanelCurrent;
    next         = task->pos.vx - MENU_PANEL_STEP_X;
    task->pos.vx = next;
    if ((s16)next < g_UIPanelTasks[4].pos.vx + 120) {
        task->pos.vx = g_UIPanelTasks[4].pos.vx + 120;
        task->state  = 0;
    }
}
