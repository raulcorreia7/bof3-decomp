/* Shared by 10 units; verify every image after a change. */
MATCH static void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameHandlers, D_80146872);
}
