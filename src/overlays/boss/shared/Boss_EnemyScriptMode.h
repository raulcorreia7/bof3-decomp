/* Shared by 29 units; verify every image after a change. */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}
