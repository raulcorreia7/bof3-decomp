#include "magic013_03.h"

/* D_801F03DC */
GuestCallback g_BMagicSnapSparkStepHandlers[2] = {GUEST_CELL(BMagic_SnapSparkLaunch), GUEST_CELL(BMagic_SnapSparkFly)};

/* D_801F03E4 */
BattleEffect g_BMagicSnapEffects[64] = {0};
