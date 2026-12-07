/* Counts the effect counter (work byte 0x0A) down; at zero it advances the effect step (work byte 0x02). */
/* Effect_CountDownAndStep (magic062, magic067, magic076, magic078, magic082, magic111, magic131, magic137, magic222),
   Effect_CountDownAndStep2 (magic131) */
/* The statements of Effect_CountDownAndStep. */
#define BMAGIC_COUNT_DOWN_AND_STEP()                                             \
    do {                                                                         \
        u8 count;                                                                \
                                                                                 \
        count                    = SELF(PartyMember)->timer - 1;                 \
        SELF(PartyMember)->timer = count;                                        \
        if (count == 0) {                                                        \
            SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1; \
        }                                                                        \
    } while (0)

/* func_801EF0E0 (magic078), func_801EF288 (magic111), func_801EF5F0 (magic076), func_801EF724 (magic222), func_801EFC00 (magic062), func_801EFD50 (magic137), func_801EFD74 (magic082), func_801F001C (magic067), func_801F0264 (magic131) */
MATCH void Effect_CountDownAndStep(void) {
    BMAGIC_COUNT_DOWN_AND_STEP();
}
