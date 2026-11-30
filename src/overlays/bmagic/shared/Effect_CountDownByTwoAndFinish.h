/* Counts the wait down by two and finishes the effect at zero. */
/* func_801EF488 (magic097), func_801EF498 (magic098), func_801EF100 (magic143), func_801F1380 (magic151) */
MATCH static void Effect_CountDownByTwoAndFinish(void) {
    PartyMember* active;

    SELF(PartyMember)->param.tick = SELF(PartyMember)->param.tick + 1;
    SELF(PartyMember)->timer      = SELF(PartyMember)->timer - 2;
    if (SELF(PartyMember)->timer == 0) {
        active             = BATTLE_ACTIVE_WORK;
        active->param.tick = active->param.tick - 1;
        Effect_Reset();
    }
}
