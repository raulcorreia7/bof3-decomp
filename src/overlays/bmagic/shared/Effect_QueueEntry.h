/* Passes the work bytes at +0x04 and +0x03 to the battle queue writer func_800AEEC8, sets the effect ticker and steps the handler. */
/* func_801EF8FC (magic038), func_801F02E4 (magic067) */
MATCH static void Effect_QueueEntry(void) {
    func_800AEEC8(SELF(PartyMember)->pick.work, SELF(PartyMember)->sub.step);
    SELF(PartyMember)->param.tick = 1;
    SELF(PartyMember)->header.step += 1;
}
