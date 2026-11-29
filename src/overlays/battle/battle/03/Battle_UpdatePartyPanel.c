#include "battle_03.h"

/* func_801E90FC */
MATCH void Battle_UpdatePartyPanel(void) {
    BattlePartyPanelStepRoutines handlers;

    handlers = g_BattlePartyPanelStepRoutines;
    handlers.steps[BATTLE_PANEL_TASK->state]();
}
