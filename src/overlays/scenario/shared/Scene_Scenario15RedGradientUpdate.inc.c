/* Shared by 2 units; verify every image after a change. */
/* func_801D0D38 (sce15ef3), func_801D10A4 (sce15ef2) */
MATCH static void Scene_Scenario15RedGradientUpdate(void) {
    SYS_DISPATCH_TASK_CELL(g_SceneScenario15RedGradientModeHandlers, mode, g_Self);
}
