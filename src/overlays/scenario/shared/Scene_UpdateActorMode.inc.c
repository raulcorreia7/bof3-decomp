/* Shared by 8 units; verify every image after a change. */
/* func_801F707C (scena08), func_801F7198 (scena13), func_801F74EC (scena05), func_801F7508 (scena03), func_801F7518 (scena10), func_801F77A8 (scena04), func_801F77F8 (scena15), func_801F7BA8 (scena12) */
MATCH static void Scene_UpdateActorMode(void) {
    SYS_DISPATCH_TASK_CELL(g_SceneActorModeHandlers, mode, g_Self);
}
