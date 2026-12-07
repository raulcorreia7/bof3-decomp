/* Shared by 3 units; verify every image after a change. */
/* func_800C1B44 (boss002), func_800C1C6C (boss025), func_800C1D58 (boss013) */
MATCH static void Boss_UpdateStepEnemy2(void) {
    SYS_DISPATCH_TASK(g_BossEnemy2StepHandlers, step, g_Self);
}
