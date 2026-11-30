/* Counts the timer up and advances the step at 120. */
/* func_801EF374 (magic120), func_801EF24C (magic122) */
MATCH static void Effect_CountUpAndStepAt120(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 120) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}
