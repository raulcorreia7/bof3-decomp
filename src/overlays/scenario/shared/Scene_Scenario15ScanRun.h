/* Shared by 2 units; verify every image after a change. */
MATCH static void Scene_Scenario15ScanRun(void) {
    SYS_DISPATCH_TASK(g_SceneScenario15ScanHandlers, mode, g_Self);
}
