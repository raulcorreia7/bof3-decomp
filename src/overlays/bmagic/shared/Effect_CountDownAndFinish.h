/* Counts the wait down and finishes the effect at zero. */
/* func_801EF3E0 (magic096), func_801EF478 (magic130) */
MATCH static void Effect_CountDownAndFinish(void) {
    PartyMember* work;

    work        = SELF(PartyMember);
    work->timer = work->timer - 1;
    if (work->timer == 0) {
        work             = BATTLE_ACTIVE_WORK;
        work->param.tick = work->param.tick - 1;
        Effect_Reset();
    }
}
