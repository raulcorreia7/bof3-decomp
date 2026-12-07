/* Shared by 12 units; verify every image after a change. */
/* func_800C190C (boss007), func_800C1950 (boss035), func_800C19E4 (boss021), func_800C1AA8 (boss002), func_800C1B6C (boss025), func_800C1BEC (boss028), func_800C1C98 (boss036), func_800C1CC4 (boss013), func_800C1CD8 (boss008), func_800C1D54 (boss052), func_800C1DB0 (boss034), func_800C1E2C (boss033) */
MATCH static void Boss_UpdateModeEnemy2(void) {
    SYS_DISPATCH_TASK(g_BossModeEnemy2Handlers, mode, g_Self);
}
