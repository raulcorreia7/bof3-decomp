/* Ring band mode that no mode reaches. */
/* func_801EF1B8 (magic055), func_801EF1B8 (magic091) */
MATCH static void func_801EF1B8(void) {
    u8 timer;

    SELF(PartyMember)->arg.count -= 1;
    SELF(PartyMember)->param.timer += 2;
    timer                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer;
    if ((timer & BYTE_MASK) == 0x10) {
        BATTLE_ACTIVE_WORK->param.timer = 0xFF;
        Effect_Reset();
    }
}
