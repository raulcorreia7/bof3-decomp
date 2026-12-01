#include "magic056_03.h"

Callback g_BMagicEffectModeHandlers[4] = {BMagic_SacrificeDomeUpdate, BMagic_SacrificeDomeUpdate, BMagic_SacrificeShadowUpdate, BMagic_SacrificeCloneUpdate};

Callback g_BMagicSacrificeDomeStepHandlers[3] = {Effect_CopyBattlerCoords, BMagic_SacrificeDomeExpand, BMagic_SacrificeDomeEnd};

Callback g_BMagicSacrificeShadowStepHandlers[4] = {Effect_CopyBattlerCoords_801EFAD8, BMagic_SacrificeShadowGrow, Effect_CountUpAndStepAt30, Effect_CountDownTimerCapped};
