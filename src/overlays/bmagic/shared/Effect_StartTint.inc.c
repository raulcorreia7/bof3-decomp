/* Counts byte 0x09 down; at zero it sets work flag 0x20, loads the tint selector with 1, clears the three tint colours and steps the handler. */
/* func_801EF448, func_801EF5F0 */
MATCH void Effect_StartTint(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.bytes.flags = 1;
        SELF(PartyMember)->tint.bytes.rgb.r = 0;
        SELF(PartyMember)->tint.bytes.rgb.g = 0;
        SELF(PartyMember)->tint.bytes.rgb.b = 0;
        SELF(PartyMember)->header.step += 1;
    }
}
