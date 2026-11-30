/* Counts the effect timer (work byte 0x09) down by two; once the byte reads negative as a signed value it ticks the effect ticker (work byte 0x0B) of the g_BattleEffectBattler and runs the effect step. */
/* func_801F0650 (magic126), func_801EF770 (magic172) */
MATCH static void Effect_TickOnTimerNegative(void) {
    PartyMember* work;
    s8           timer;

    work            = SELF(PartyMember);
    timer           = work->arg.count - 2;
    work->arg.count = timer;
    if (timer < 0) {
        work             = g_BattleEffectBattler;
        work->param.tick = work->param.tick - 1;
        Effect_Reset();
    }
}
