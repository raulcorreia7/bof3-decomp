#include "battle_03.h"

/* func_801E9074 */
MATCH void Battle_UpdatePanel(void) {
    BattlePanelModeRoutines handlers;

    handlers = g_BattlePanelModeRoutines;
    handlers.modes[g_UIPanelCurrent->mode]();
}
