#include "battle_03.h"

/* func_801D1C90 */
MATCH void Battle_StartCommands(void) {
    int index = 0;
    Battle_ClearTurnRecords();
    func_801DA7D4();
    g_Battle.command_count = index;
    if (g_Battle.flags & BATTLE_STATE_COMMAND_ARMED) {
        func_801DD29C();
        g_Battle.phase.mode = BATTLE_MODE_TURN_SETUP;
        return;
    }
    func_801DE1D4();
    g_Battle.phase.step++;
}
