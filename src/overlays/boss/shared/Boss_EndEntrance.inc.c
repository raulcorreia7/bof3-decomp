/* Shared by 2 units; verify every image after a change. */
/* func_800C18B8 (boss022), func_800C1940 (boss018) */
MATCH static void Boss_EndEntrance(void) {
    if (Script_AnimStepOnce() != 0) {
        ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    }
}
