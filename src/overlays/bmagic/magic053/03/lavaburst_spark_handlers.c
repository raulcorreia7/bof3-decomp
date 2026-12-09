#include "magic053_03.h"

/* D_801F056C */
GuestCallback g_BMagicLavaburstSparkStepHandlers[3] = {
    GUEST_CELL(BMagic_FireSparkPlace), GUEST_CELL(BMagic_LavaburstSparkExpand), GUEST_CELL(BMagic_LavaburstSparkFade)};
