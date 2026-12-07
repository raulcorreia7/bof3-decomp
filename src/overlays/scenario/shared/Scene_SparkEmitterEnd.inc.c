/* Shared by 2 units; verify every image after a change. */
MATCH static void Scene_SparkEmitterEnd(void) {
    if (!(Scene_SparksUpdate() & BYTE_MASK)) {
        Actor_Clear();
    }
}
