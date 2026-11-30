/* Counts byte 0x09 down; at zero it loads byte 0x0B with a random value below 16, clears bytes 0x09 and 0x0A and steps the handler. */
/* func_801EF114, func_801EF124 */
MATCH static void Effect_CountDownAndPickRandom(void) {
    u8 counter;

    counter                      = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = counter;
    if (!(counter & BYTE_MASK)) {
        SELF(PartyMember)->param.tick = RANDOM_MASK(0xF);
        SELF(PartyMember)->arg.count  = 0;
        SELF(PartyMember)->timer      = 0;
        SELF(PartyMember)->header.step += 1;
    }
}
