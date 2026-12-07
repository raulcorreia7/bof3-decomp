/* Marks the selected battlers pending. */
/* func_801EF2EC (magic120), func_801EF1C4 (magic122) */
MATCH static void Effect_CountUpTimerCallSelector(void) {
    PartyMember* work;
    u8           timer;

    work              = SELF(PartyMember);
    work->param.timer = work->param.timer - 1;
    work              = SELF(PartyMember);
    timer             = work->arg.count + 1;
    work->arg.count   = timer;
    if (timer == 24) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}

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

/* Raises the effect ticker, lowers the work byte at +0x04 and counts the counter at +0x09; at 136 it sets the active battler's ticker to 0xFF and clears the effect. */
/* func_801EF3C4 (magic120), func_801EF29C (magic122) */
MATCH static void Effect_CountUpAndEndAt136(void) {
    u8 counter;

    SELF(PartyMember)->param.timer += 1;
    SELF(PartyMember)->pick.vars -= 1;
    counter                      = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = counter;
    if ((counter & BYTE_MASK) == 0x88) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}
