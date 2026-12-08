/* Steps the sparkle effect through its handler table and draws its disc, rays and wedges while active. */
#include "overlays/bmagic/shared/Effect_SparkleStepBody.inc.c"

/* func_801EF37C (magic162, magic168), func_801EF380 (magic070, magic071, magic072), func_801F01DC (magic086), func_801F03F4 (magic075) */
MATCH void Effect_SparkleStep(void) {
    EFFECT_SPARKLE_STEP_BODY(BMagicSparkleStepHandlers, g_BMagicSparkleStepHandlers, g_BMagicSparkle,
                             EFFECT_SPARKLE_IN_USE);
}
