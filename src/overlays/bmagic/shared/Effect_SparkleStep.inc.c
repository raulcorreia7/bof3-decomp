/* Runs the step that header.step of the current sparkle selects. */
/* func_801EF37C (magic162, magic168), func_801EF380 (magic070, magic071, magic072) */
MATCH void Effect_SparkleStep(void) {
#define BMAGIC_SPARKLE_HANDLERS_T BMagicSparkleStepHandlers
#define BMAGIC_SPARKLE_HANDLERS   g_BMagicSparkleStepHandlers
#define BMAGIC_SPARKLE_WORK       g_BMagicSparkle
#define BMAGIC_SPARKLE_IN_USE     EFFECT_SPARKLE_IN_USE
#include "overlays/bmagic/shared/Effect_SparkleStepBody.inc.c"
}
