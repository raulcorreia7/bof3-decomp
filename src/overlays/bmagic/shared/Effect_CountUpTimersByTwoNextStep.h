/* Counts the timer and the wait up by two; advances the step at timer 0x10. */
/* func_801EF2D4 (magic009), func_801EF034 (magic145), func_801EF520 (magic146) */
MATCH static void Effect_CountUpTimersByTwoNextStep(void) {
    SELF(PartyMember)->arg.count += 2;
    SELF(PartyMember)->timer += 2;
    if (SELF(PartyMember)->arg.count == 0x10) {
        BMagic_NextStep();
    }
}
