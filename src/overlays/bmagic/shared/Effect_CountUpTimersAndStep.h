/* Counts the timer and the wait up; advances the step when the wait reaches 16. */
/* func_801EF114 (magic040), func_801EFC28 (magic126) */
MATCH static void Effect_CountUpTimersAndStep(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->arg.count++;
    work = SELF(PartyMember);
    work->timer++;
    if (work->timer == 16) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}
