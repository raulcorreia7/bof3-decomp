#include "battle_15.h"

MATCH void func_800B0A54(void) {
    s16 value;

    value                    = g_UIPanelCurrent->pos.vy;
    g_UIPanelCurrent->pos.vy = (value < 0x29 ? value + 16 : 41);
    Battle_DrawChoiceBoxes(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
}
