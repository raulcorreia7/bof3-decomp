#include "battle_15.h"

MATCH void func_800B258C(void) {
    MenuPanelTask* task = g_UIPanelCurrent;
    Battle_DrawUseEquipBoxes(task->pos.vx, task->pos.vy, task->unk_0B);
}
