/* Advances the step when the ticker is zero. */
/* func_801EF528 (magic083), func_801F00B4 (magic151) */
MATCH static void Effect_StepOnZeroTick(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->param.tick == 0) {
        work->header.step++;
    }
}
