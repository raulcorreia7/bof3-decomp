/* Shared by 8 units; verify every image after a change. */
MATCH static void Scene_UpdateActorMode(void) {
    SYS_DISPATCH_TASK(g_SceneActorModeHandlers, mode, g_Self);
}
