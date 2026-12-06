/* Moves the effect's actor one drift step and releases the ticker when the timer runs out. */
/* func_801EF59C (magic067), func_801EF2C4 (magic137) */
MATCH void Effect_Drift(void) {
    PartyMember* member;
    u8           timer;
    u8           ticks;

    ticks                          = SELF(PartyMember)->param.timer + 1;
    SELF(PartyMember)->param.timer = ticks + (SELF(PartyMember)->arg.count >> 6);
    if (g_FrameCount & 1) {
        SELF(PartyMember)->timer -= 1;
    }
    SELF(PartyMember)->vars[0] = 0x2000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    member            = SELF(PartyMember);
    timer             = member->arg.count - 2;
    member->arg.count = timer;
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    if (timer == 48) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}
