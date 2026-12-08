#include "magic225_03.h"

Callback     g_BMagicEffectModeHandlers[1] ALIGNED(4)          = {(Callback)BMagic_TemptationFlashUpdate};
RGBU8        g_BMagicTemptationGlowColors[4] ALIGNED(4)        = {{6, 2, 0}, {6, 6, 0}, {0, 4, 0}, {0, 6, 0}};
Callback     g_BMagicTemptationFlashStepHandlers[5] ALIGNED(4) = {(Callback)BMagic_TemptationFlashStart, (Callback)BMagic_TemptationFlashRise, (Callback)Effect_CountUpAndStep,
                                                                  (Callback)BMagic_TemptationFlashWait, (Callback)BMagic_TemptationFlashEnd};
Callback     g_BMagicTemptationActorStepHandlers[4] ALIGNED(4) = {(Callback)BMagic_TemptationActorUpdate, (Callback)BMagic_TemptationActorPlace, (Callback)BMagic_TemptationActorFly,
                                                                  (Callback)BMagic_TemptationActorEnd};
BattleEffect g_BMagicTemptationActors[32] ALIGNED(4)           = {{0}};
