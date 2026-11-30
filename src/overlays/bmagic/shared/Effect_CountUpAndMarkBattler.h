/* Raises the work counter at byte 0x09 and the timer at byte 0x0A each frame and, when the counter reaches 0x19, sets the high bit of the active battler's effect ticker byte and advances the effect state. */
/* func_801EF6A4 (magic144), func_801EF990 (magic092) */
MATCH static void Effect_CountUpAndMarkBattler(void) {
    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->timer += 1;
    if (SELF(PartyMember)->arg.count == 0x19) {
        BATTLE_ACTIVE_WORK->param.tick |= 0x80;
        SELF(PartyMember)->header.step += 1;
    }
}
