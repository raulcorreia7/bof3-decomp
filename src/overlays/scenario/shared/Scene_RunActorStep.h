/* Shared by 2 units; verify every image after a change. */
MATCH static void Scene_RunActorStep(void) {
    SYS_DISPATCH_TASK(g_SceneActorStepHandlers, 2, g_Self);
}
