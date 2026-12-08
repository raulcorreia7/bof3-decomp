/* Records the current battle magic trail position. */
/* func_801F02A0 (magic044), func_801F02B0 (magic173) */
MATCH static void Effect_RecordTrail(void) {
    s32 i;

    BMAGIC_SHIFT_TRAIL(BMagic_Trail)
    BMagic_Trail[SELF(PartyMember)->pick.variant][SELF(PartyMember)->param.timer].vx =
        SELF(PartyMember)->screen_x.value;
    BMagic_Trail[SELF(PartyMember)->pick.variant][SELF(PartyMember)->param.timer].vy =
        SELF(PartyMember)->screen_y.value;
}

/* Clears the current battle magic trail slot. */
/* func_801F0390 (magic044), func_801F03A0 (magic173) */
MATCH static void Effect_ClearTrail(void) {
    s32 i;

    BMAGIC_SHIFT_TRAIL(BMagic_Trail)
    BMagic_Trail[SELF(PartyMember)->pick.variant][SELF(PartyMember)->param.timer].vx = -1;
    BMagic_Trail[SELF(PartyMember)->pick.variant][SELF(PartyMember)->param.timer].vy = -1;
}
