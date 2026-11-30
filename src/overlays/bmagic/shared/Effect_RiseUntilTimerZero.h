/* Raises the effect and clears the actor when the counter ends; verify every image after a change. */
MATCH static void Effect_RiseUntilTimerZero(void) {
    PartyMember* work = SELF(PartyMember);
    u8           timer;

    work->work[2] += 0x20;

    timer           = work->arg.count - 1;
    work->arg.count = timer;
    if (timer == 0) {
        g_BattleEffectBattler->param.tick -= 1;
        Effect_Reset();
    }
}
