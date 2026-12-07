/* Sparkle step 1: sways the current sparkle while its radius grows by 1 per frame until it reaches its rise, then advances the step. */
/* func_801EF678 (magic162, magic168), func_801EF67C (magic070, magic071, magic072) */
MATCH static void Effect_SparkleGrow(void) {
    s32 wave;
    u16 phase;
    u8  tick;

    BMAGIC_SWAY_ADVANCE_WORK(g_BMagicSparkle)
}

/* Sparkle step 2: sways the current sparkle, shrinks its radius every fourth frame and counts its timer down. */
/* func_801EF728 (magic162, magic168), func_801EF72C (magic070, magic071, magic072) */
MATCH static void Effect_SparkleFade(void) {
    u16 phase;
    u8  timer;

    BMAGIC_SWAY_EFFECT_WORK(g_BMagicSparkle, Effect_SparkleClear)
}
