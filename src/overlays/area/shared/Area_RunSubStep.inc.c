/* Shared by 12 units; verify every image after a change. */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->vars[1]);
}
