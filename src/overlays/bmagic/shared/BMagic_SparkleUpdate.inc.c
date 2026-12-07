/* The module entry: runs the task step that header.mode selects from g_BMagicSparkleModeHandlers. */
/* BMagic_UpdateEffectSteps (magic070), BMagic_UpdateEffectSteps (magic071), BMagic_UpdateEffectSteps (magic072) */
/* func_801EEC28 */
MATCH void BMagic_SparkleUpdate(void) {
    BMagicSparkleModeHandlers handlers;
    PartyMember*              active;
    u8                        i;

    BMAGIC_DISPATCH_STEP_HANDLERS(g_BMagicSparkleModeHandlers, header.mode);
    for (i = 0; i < EFFECT_SPARKLE_COUNT; i++) {
        if (g_BMagicSparkles[i].header.flags & EFFECT_SPARKLE_IN_USE) {
            active                = g_BattleEffectBattler;
            g_BMagicSparkle       = &g_BMagicSparkles[i];
            g_BattleEffectBattler = g_BMagicSparkles[i].battler;
            Effect_SparkleUpdateMode();
            g_BattleEffectBattler = active;
        }
    }
}
