/* Advances the step while the ticker is under 2. */
/* func_801EEE68 (magic013), func_801EF070 (magic088), func_801EF048 (magic167) */
MATCH static void Effect_Pause(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->param.tick < 2) {
        work->header.mode++;
    }
}
