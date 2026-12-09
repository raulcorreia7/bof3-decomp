/* Sets the actor matrix like Effect_SetActorMatrix, with depth from the active battler. */
/* func_801EF728 (magic053), func_801EF664 (magic219), func_801EF938 (magic220), func_801EF75C (magic226) */
MATCH static void Effect_SetActiveActorMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    BMAGIC_SET_ACTOR_MATRIX_SPAN(g_BattleEffectBattler);
}
