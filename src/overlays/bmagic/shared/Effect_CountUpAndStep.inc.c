/* Counts the effect timer (work byte 0x09) up; at 0x10 it advances the effect step (work byte 0x02). */
/* Effect_CountUpAndStep (magic062, magic067, magic079, magic082, magic086, magic088, magic111, magic137, magic167,
   magic223, magic225), Effect_CountUpAndStep_801EFF08 (magic079) */
/* The statements of Effect_CountUpAndStep. */
#define BMAGIC_COUNT_UP_AND_STEP()                                               \
    do {                                                                         \
        u8 timer;                                                                \
                                                                                 \
        timer                        = SELF(PartyMember)->arg.count + 1;         \
        SELF(PartyMember)->arg.count = timer;                                    \
        if (timer == 16) {                                                       \
            SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1; \
        }                                                                        \
    } while (0)

/* func_801EF0F8 (magic223), func_801EF238 (magic111), func_801EF3C0 (magic167), func_801EF588 (magic062), func_801EF59C (magic088), func_801EF5D8 (magic225), func_801EF630 (magic082), func_801EF784 (magic086), func_801EFCDC (magic079), func_801EFD00 (magic137), func_801EFFCC (magic067) */
MATCH void Effect_CountUpAndStep(void) {
    BMAGIC_COUNT_UP_AND_STEP();
}
