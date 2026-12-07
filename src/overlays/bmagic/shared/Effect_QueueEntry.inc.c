/* Passes the work bytes at +0x04 and +0x03 to the battle queue writer func_800AEEC8, sets the effect ticker and steps the handler. */
/* func_801EF8FC (magic038), func_801F02E4 (magic067) */
MATCH void Effect_QueueEntry(void) {
    Battle_QueueModeEffect(SELF(PartyMember)->pick.vars, SELF(PartyMember)->sub.sub_step);
    SELF(PartyMember)->param.timer = 1;
    SELF(PartyMember)->header.step += 1;
}
