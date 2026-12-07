/* Shared by 2 units; verify every image after a change. */
/* func_801F6F14 (scena07), func_801F7A9C (scena08) */
MATCH static void Scene_SparkEmitterEnd(void) {
    if (!(Scene_SparksUpdate() & BYTE_MASK)) {
        Actor_Clear();
    }
}
