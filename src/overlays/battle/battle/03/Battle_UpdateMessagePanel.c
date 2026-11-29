#include "battle_03.h"

/* func_801EA7DC */
MATCH void Battle_UpdateMessagePanel(void) {
    StepRoutines4 table = g_BattleMessagePanelStepRoutines;

    table.steps[g_UIPanelCurrent->state]();
}
