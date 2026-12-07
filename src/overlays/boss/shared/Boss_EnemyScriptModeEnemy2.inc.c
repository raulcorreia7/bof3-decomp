/* Shared by 7 units; verify every image after a change. */
/* func_800C19B4 (boss007), func_800C19F8 (boss035), func_800C1A80 (boss021), func_800C1C08 (boss002), func_800C1D2C (boss025), func_800C1D40 (boss036), func_800C1D74 (boss008), func_800C1E58 (boss013, boss034) */
MATCH static void Boss_EnemyScriptModeEnemy2(s32 mode) {
    g_BossEnemyScriptEnemy2ModeHandlers[(u8)mode]();
}
