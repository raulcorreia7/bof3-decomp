/* Shared by 2 units; verify every image after a change. */
/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}
