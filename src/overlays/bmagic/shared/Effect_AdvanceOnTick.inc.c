/* func_801EEF0C (magic107), func_801EF090 (magic108) */
MATCH static void Effect_AdvanceOnTick(void) {
    SELF(PartyMember)->arg.count += EFFECT_TICK_INCREMENT;
    if (SELF(PartyMember)->arg.count == EFFECT_TICK_LIMIT) {
        SELF(PartyMember)->header.mode += 1;
    }
}
