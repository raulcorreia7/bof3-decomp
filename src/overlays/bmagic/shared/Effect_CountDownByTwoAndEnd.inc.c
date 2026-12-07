/* Counts the wait down by two and finishes the effect at zero. */
/* func_801EF488 (magic097), func_801EF498 (magic098), func_801EF100 (magic143), func_801F1380 (magic151) */
MATCH void Effect_CountDownByTwoAndEnd(void) {
    PartyMember* active;

    SELF(PartyMember)->param.timer = SELF(PartyMember)->param.timer + 1;
    SELF(PartyMember)->timer       = SELF(PartyMember)->timer - 2;
    if (SELF(PartyMember)->timer == 0) {
        active              = g_BattleEffectBattler;
        active->param.timer = active->param.timer - 1;
        Effect_Reset();
    }
}
