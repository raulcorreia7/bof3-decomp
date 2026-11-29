#include "shop_00.h"

/* func_801E44A0 */
MATCH void Shop_Panel17Step2(void) {
    MenuPanelTask* task_root;
    u16            next_val;

    task_root         = g_UIPanelCurrent;
    next_val          = task_root->pos.vy - 0x10;
    task_root->pos.vy = next_val;
    if ((s16)next_val < 0x80) {
        task_root->pos.vy = 128;
        task_root->state  = 0;
    }
}
