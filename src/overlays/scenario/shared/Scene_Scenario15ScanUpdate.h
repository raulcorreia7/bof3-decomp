/* Shared by 2 units; verify every image after a change. */
MATCH static void Scene_Scenario15ScanUpdate(void) {
    SYS_DISPATCH_TASK(g_SceneScenario15ScanModeHandlers, mode, g_Self);
}
