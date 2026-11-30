/* Records the current battle magic trail position. */
/* func_801F02A0 (magic044), func_801F02B0 (magic173) */
MATCH static void Effect_RecordTrail(void) {
    s32 i;

    BMAGIC_SHIFT_TRAIL(BMagic_Trail)
    BMagic_Trail[SELF(PartyMember)->pick.variant][SELF(PartyMember)->param.tick].vx = SELF(PartyMember)->screen_x.value;
    BMagic_Trail[SELF(PartyMember)->pick.variant][SELF(PartyMember)->param.tick].vy = SELF(PartyMember)->screen_y.value;
}
