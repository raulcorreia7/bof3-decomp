/* Counts the ticker down and advances the step at zero. */
/* func_801EF8A0 (magic086), func_801EF348 (magic096) */
MATCH static void Effect_CountDownTickerAndStep(void) {
    u8 timer;

    timer                         = SELF(PartyMember)->param.tick - 1;
    SELF(PartyMember)->param.tick = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}
