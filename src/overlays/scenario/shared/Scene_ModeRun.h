/* Shared by 2 units; verify every image after a change. */
MATCH static void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.state_04);
}
