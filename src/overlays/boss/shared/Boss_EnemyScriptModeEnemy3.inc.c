/* Shared by 3 units; verify every image after a change. */
/* func_800C1D00 (boss002), func_800C1E60 (boss008), func_800C20F0 (boss025) */
MATCH static void Boss_EnemyScriptModeEnemy3(s32 mode) {
    g_BossEnemyScriptEnemy3ModeHandlers[(u8)mode]();
}
