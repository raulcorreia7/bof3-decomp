#include "battle_03.h"

/* func_801E91FC */
MATCH void Battle_UpdateMenuRowsPanel(void) {
    BattleMenuRowsPanelStepRoutines handlers;

    handlers = g_BattleMenuRowsPanelStepRoutines;
    handlers.steps[BATTLE_PANEL_TASK->state]();
}
