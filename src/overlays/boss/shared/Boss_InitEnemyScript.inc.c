/* Shared by 2 units; verify every image after a change. */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}
