#include "magic144_03.h"

Callback g_BMagicWallOfFireTargetStepHandlers[4] = {BMagic_WallOfFireTargetSpawn, BMagic_WallOfFireTargetHit, Effect_StepOnOwnTickFlag, BMagic_WallOfFireTargetEnd};
