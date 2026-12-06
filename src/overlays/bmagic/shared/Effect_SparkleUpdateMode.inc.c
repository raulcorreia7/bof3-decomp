/* Runs the handler that header.mode of the current sparkle selects from g_BMagicSparkleRecordModeHandlers. */
/* func_801EF33C (magic070), func_801EF33C (magic071), func_801EF33C (magic072) */
MATCH void Effect_SparkleUpdateMode(void) {
    BMagicEffect* work;

    work = g_BMagicSparkle;
    g_BMagicSparkleRecordModeHandlers[work->header.mode]();
}
