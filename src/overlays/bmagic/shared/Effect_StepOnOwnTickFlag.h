/* Advances the step while the effect's own ticker flag 0x80 is set. */
/* func_801EF350 (magic092), func_801EF11C (magic144) */
MATCH static void Effect_StepOnOwnTickFlag(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->param.tick & 0x80) {
        work->header.step++;
    }
}
