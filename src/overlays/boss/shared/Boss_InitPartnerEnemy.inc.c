/* Installs the enemy work script, battle-task and table pointers D_800C1B1C, func_800C19A4 and D_800C1B28, raises its 0x8 flag and moves the task work to mode 2. */
/* func_800C1940 */
MATCH static void Boss_InitPartnerEnemy(void) {
    EnemyBattler* work;

    work                 = g_BattleCurrentEnemy;
    work->script         = g_BossEnemyScripts;
    work->script_handler = Boss_RunPartnerScript;
    work->turn.action_flags.value |= BATTLER_ACTION_OWN_MODE;
    work->sound_ids = g_BossEnemySoundIds;
    ACTOR_SET_MODE(2);
    Script_AnimStepLoop();
}
