/* Counts the effect timer (work byte 0x09) down; at zero it advances the effect step (work byte 0x02). */
/* Effect_CountDownTimerStep (magic088, magic096, magic110, magic113, magic130), Effect_CountDownTimerStep_801EF42C
   (magic130) */
/* The statements of Effect_CountDownTimerStep. */
#define BMAGIC_COUNT_DOWN_TIMER_STEP()                                           \
    do {                                                                         \
        u8 timer;                                                                \
                                                                                 \
        timer                        = SELF(PartyMember)->arg.count - 1;         \
        SELF(PartyMember)->arg.count = timer;                                    \
        if (timer == 0) {                                                        \
            SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1; \
        }                                                                        \
    } while (0)

/* func_801EF194 (magic130), func_801EF394 (magic096), func_801EF4DC (magic110), func_801EF990 (magic088), func_801F0868 (magic113) */
MATCH void Effect_CountDownTimerStep(void) {
    BMAGIC_COUNT_DOWN_TIMER_STEP();
}
