/* Shared by 2 units; verify every image after a change. */
/* func_801F7A00 (scena06), func_801F7A60 (scena02) */
MATCH static void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}
