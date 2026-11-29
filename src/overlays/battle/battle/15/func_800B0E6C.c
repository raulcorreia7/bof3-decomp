#include "battle_15.h"

MATCH void func_800B0E6C(void) {
    s16 value;

    Battle_DrawGeneList();
    value = g_UIPanelCurrent->pos.vx;
    if (value < -0xA4) {
        UI_PanelClear();
    } else {
        g_UIPanelCurrent->pos.vx = (value - 32);
    }
}
