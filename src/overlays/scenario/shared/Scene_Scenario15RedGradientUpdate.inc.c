/* Shared by 2 units; verify every image after a change. */
MATCH static void Scene_Scenario15RedGradientUpdate(void) {
    SYS_DISPATCH_TASK(g_SceneScenario15RedGradientModeHandlers, mode, g_Self);
}
