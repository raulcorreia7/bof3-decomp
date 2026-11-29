#include "battle_15.h"

/* func_800ACF80 */
MATCH void Battle_ClearEnemyBattlers(void) {
    u8 i;

    for (i = 0; i < ENCOUNTER_ENEMY_COUNT; i++) {
        g_BattleEnemyBattlers[i].header.flags = 0;
        g_BattleEnemyBattlers[i].header.mode  = 0;
        g_BattleEnemyBattlers[i].header.step  = 0;
        g_BattleEnemyBattlers[i].unk_03       = 0;
        g_BattleEnemyBattlers[i].unk_04       = 0;
    }
}
