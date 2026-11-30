/* Raises the effect and clears the actor when the counter ends; verify every image after a change. */
MATCH static void Effect_RiseUntilTimerZero(void) {
    PartyMember* member = SELF(PartyMember);
    u8           timer;

    member->work[2] += 0x20;

    timer             = member->arg.count - 1;
    member->arg.count = timer;
    if (timer == 0) {
        g_BattleEffectBattler->param.tick -= 1;
        Effect_Reset();
    }
}
