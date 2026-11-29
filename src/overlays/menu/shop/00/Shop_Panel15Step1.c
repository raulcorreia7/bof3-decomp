#include "shop_00.h"

/* func_801E4278 */
MATCH void Shop_Panel15Step1(void) {
    MenuPanelTask* task_root;
    u16            next_val;
    s16            clamp_val;

    task_root         = g_UIPanelCurrent;
    next_val          = (task_root->pos.vx - 0x20);
    task_root->pos.vx = next_val;
    if ((s16)next_val < -120) {
        clamp_val         = -120;
        task_root->pos.vx = clamp_val;
        task_root->state  = 0;
    }
}
