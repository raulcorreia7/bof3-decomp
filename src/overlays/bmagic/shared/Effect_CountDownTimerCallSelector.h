/* Counts the timer down; at zero selects the target (0x20) and advances the step. */
/* func_801EEF3C (magic067), func_801EEEFC (magic137) */
MATCH static void Effect_CountDownTimerCallSelector(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x20);
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}
