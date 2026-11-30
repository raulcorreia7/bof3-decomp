/* Counts the work counter at byte 0x09 down; at zero the active battler's effect ticker byte drops by one and the effect work record is cleared. */
/* func_801F0134 (magic144), func_801F0420 (magic092) */
MATCH static void Effect_TickCounter(void) {
    u8 counter;

    counter                      = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = counter;
    if (!(counter & BYTE_MASK)) {
        BATTLE_ACTIVE_WORK->param.tick -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.step     = 0;
        SELF(PartyMember)->pick.work    = 0;
    }
}
