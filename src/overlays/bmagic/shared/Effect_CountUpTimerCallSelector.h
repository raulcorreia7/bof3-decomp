/* Marks the selected battlers pending. */
/* func_801EF2EC (magic120), func_801EF1C4 (magic122) */
MATCH static void Effect_CountUpTimerCallSelector(void) {
    PartyMember* work;
    u8           timer;

    work             = SELF(PartyMember);
    work->param.tick = work->param.tick - 1;
    work             = SELF(PartyMember);
    timer            = work->arg.count + 1;
    work->arg.count  = timer;
    if (timer == 24) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}
