#include "battle_03.h"

/* clears one local/enemy ranking scratch set across all battlers.
 */
/* func_801DB494 */
MATCH void Battle_ClearTurnRecords(void) {
    u8 index;

    index = 0u;
    while (index < 3u) {
        g_Game.members[index].u.turn.command.type       = 0u;
        g_Game.members[index].u.turn.damage_flags.value = 0u;
        index += 1u;
    }

    index = 0u;
    while (index < 8u) {
        g_BattleEnemyBattlers[index].turn.command.type       = 0u;
        g_BattleEnemyBattlers[index].turn.damage_flags.value = 0u;
        index += 1u;
    }
}
