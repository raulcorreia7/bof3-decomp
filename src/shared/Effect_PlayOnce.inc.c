/* Plays the effect the target selector chose and clears it. */
/* Effect_PlayOnce (boss050, magic008, magic010, magic015, magic020, magic117, magic145, magic146),
   Effect_PlayOnce_801EF344 (magic117) */
/* The statements of Effect_PlayOnce; each member has no locals. */
#define BATTLE_PLAY_ONCE()                                  \
    Battle_MarkDamaged(g_Battle.target_selector);           \
    /* FAKE: keeps the flag load after the request call. */ \
    FAKE_BARRIER();                                         \
    g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;          \
    Effect_Reset()

/* func_800C1AEC (boss050), func_801EEDE4 (magic145), func_801EEF58 (magic010), func_801EEFB8 (magic117), func_801EF004 (magic146), func_801EF010 (magic008), func_801EF200 (magic015), func_801EF350 (magic020) */
MATCH void Effect_PlayOnce(void) {
    BATTLE_PLAY_ONCE();
}
