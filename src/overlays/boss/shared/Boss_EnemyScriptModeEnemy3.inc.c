/* Shared by 3 units; verify every image after a change. */
MATCH static void Boss_EnemyScriptModeEnemy3(s32 mode) {
    g_BossEnemyScriptEnemy3ModeHandlers[(u8)mode]();
}
