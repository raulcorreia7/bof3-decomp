/* The enemy setup of a battle: the scripted encounter and the enemy init. */
#include "battle_15.h"

/* func_800ABBE0 */
MATCH void Battle_LoadScriptedEncounter(void) {
    Battle_LoadEncounterEnemies();
    g_BattleLoadScriptedEncounterHandlers[g_Battle.encounter]();
}

/* func_800ABC28 */
MATCH static void Battle_DoNothing_800ABC28(void) {
}

/* func_800ABC30 */
MATCH void Battle_InitEnemies(void) {
    s32 loop_count;
    s32 count;

    loop_count           = 0;
    count                = 0;
    g_Battle.enemy_count = 0;
    do {
        if (D_801463DC[loop_count & BYTE_MASK].active != 0) {
            Battle_InitEnemy(count, D_801463DC[loop_count & BYTE_MASK].id, D_801463DC[loop_count & BYTE_MASK].pos.x, D_801463DC[loop_count & BYTE_MASK].pos.y);
            count += 1;
        }
        loop_count += 1;
    } while ((loop_count & BYTE_MASK) < 8u);
    g_Battle.living_enemy_count = g_Battle.enemy_count;
}
