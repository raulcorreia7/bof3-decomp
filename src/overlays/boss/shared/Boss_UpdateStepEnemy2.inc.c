/* Shared by 3 units; verify every image after a change. */
MATCH static void Boss_UpdateStepEnemy2(void) {
    SYS_DISPATCH_TASK(g_BossEnemy2StepHandlers, step, g_Self);
}
