/* Shared by 18 units; verify every image after a change. */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}
