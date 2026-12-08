/* Installs the enemy work script, mode and table pointers D_800C1990, func_800C18AC and D_800C199C, raises its 0x8 flag and moves the task work to mode 2. */
/* func_800C1848 */
MATCH static void Boss_InitEnemy(void) {
    EnemyBattler* work;

    work                 = g_BattleCurrentEnemy;
    work->script         = D_800C1990;
    work->script_handler = Boss_EnemyScriptMode;
    work->turn.action_flags.value |= BATTLER_ACTION_OWN_MODE;
    work->sound_ids = D_800C199C;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    Script_AnimStepLoop();
}
