/* Sparkle step 2: sways the current sparkle, shrinks its radius every fourth frame and counts its timer down. */
/* func_801EF72C (magic070), func_801EF72C (magic071), func_801EF72C (magic072) */
MATCH static void Effect_SparkleFade(void) {
    u16 phase;
    u8  timer;

    BMAGIC_SWAY_EFFECT_WORK(g_BMagicSparkle, Effect_SparkleClear)
}
