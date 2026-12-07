/* Counts the wait down and finishes the effect at zero. */
/* func_801EF3E0 (magic096), func_801EF478 (magic130) */
MATCH void Effect_CountDownAndEnd(void) {
    PartyMember* work;

    work        = SELF(PartyMember);
    work->timer = work->timer - 1;
    if (work->timer == 0) {
        work              = g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Effect_Reset();
    }
}
