#include "magic092_03.h"

Callback g_BMagicFireblastTargetStepHandlers[4] = {BMagic_FireblastTargetSpawn, BMagic_FireblastTargetHit, Effect_StepOnOwnTickFlag, BMagic_FireblastTargetEnd};
