/* Shared by 7 units; verify every image after a change. */
MATCH static void Boss_EnemyScriptModeEnemy2(s32 mode) {
    g_BossEnemyScriptEnemy2ModeHandlers[(u8)mode]();
}
