/* Advances the step when the work record's ticker is one. */
/* func_801EEFC4 (magic041), func_801EEE8C (magic118) */
MATCH static void Effect_NextStepOnWorkLastTick(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->param.tick == 1) {
        work->header.mode = work->header.mode + 1;
    }
}
