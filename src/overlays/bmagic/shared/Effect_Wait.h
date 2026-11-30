/* Raises the ticker and counts the timer down; at zero advances the step. */
/* func_801EF3E4 (magic099), func_801F1318 (magic151) */
MATCH static void Effect_Wait(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->param.tick++;
    work = SELF(PartyMember);
    work->arg.count--;
    if (work->arg.count == 0) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}
