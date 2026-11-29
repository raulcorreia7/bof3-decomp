#include "battle_03.h"

/* func_801EA7DC */
MATCH void Battle_UpdateMessagePanel(void) {
    BattleMessagePanelStepRoutines table = g_BattleMessagePanelStepRoutines;

    table.steps[g_UIPanelCurrent->state]();
}
