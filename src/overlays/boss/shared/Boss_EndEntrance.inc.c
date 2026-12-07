/* Shared by 2 units; verify every image after a change. */
MATCH static void Boss_EndEntrance(void) {
    if (Script_AnimStepOnce() != 0) {
        ACTOR_SET_MODE(2);
    }
}
