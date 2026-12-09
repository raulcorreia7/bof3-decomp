/* Runs the handler that header.mode of the current sparkle selects from g_BMagicSparkleRecordModeHandlers. */
/* func_801EF338 (magic162, magic168), func_801EF33C (magic070, magic071, magic072) */
MATCH void Effect_SparkleUpdateMode(void) {
    BMagicEffect* work;

    work = g_BMagicSparkle;
    CALL_GUEST(g_BMagicSparkleRecordModeHandlers[work->header.mode])();
}
