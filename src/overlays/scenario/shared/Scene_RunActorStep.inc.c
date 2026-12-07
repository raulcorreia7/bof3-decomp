/* Shared by 2 units; verify every image after a change. */
/* func_801F6E10 (scena07), func_801F796C (scena08) */
MATCH static void Scene_RunActorStep(void) {
    SYS_DISPATCH_TASK(g_SceneActorStepHandlers, step, g_Self);
}
