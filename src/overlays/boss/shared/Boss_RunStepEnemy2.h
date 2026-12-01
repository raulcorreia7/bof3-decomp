/* Shared by 3 units; verify every image after a change. */
MATCH static void Boss_RunStepEnemy2(void) {
    SYS_DISPATCH_TASK(g_BossEnemy2StepHandlers, 2, g_Self);
}
