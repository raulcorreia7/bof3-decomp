/* Sets the current boss enemy script, mode handler and action table and starts task mode 2. */
/* func_800C1980 (boss038), func_800C1858 (boss051) */
MATCH static void Boss_SetEnemyScript(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScript, GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode),
                                g_BossEnemyActions);
}
