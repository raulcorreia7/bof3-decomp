#include "battle_15.h"

MATCH void func_800B0E24(void) {
    s16 current;

    Battle_DrawGeneList();
    current                  = g_UIPanelCurrent->pos.vx;
    g_UIPanelCurrent->pos.vx = (current < 91 ? current + 32 : 91);
}
