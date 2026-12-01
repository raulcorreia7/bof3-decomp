/* Task mode 3: once fewer than EFFECT_SPARKLE_FEW_LEFT sparkles are alive, reloads the timer with 8 and advances header.mode. */
MATCH static void Effect_SparkleWait(void) {
    BMagic_AdvanceEffectStep(EFFECT_SPARKLE_FEW_LEFT);
}
