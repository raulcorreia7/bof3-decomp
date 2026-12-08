#include "magic225_03.h"

/* D_801F0388 */
Callback     g_BMagicEffectModeHandlers[1] ALIGNED(4)          = {(Callback)BMagic_TemptationFlashUpdate};
/* D_801F038C */
RGBU8        g_BMagicTemptationGlowColors[4] ALIGNED(4)        = {{6, 2, 0}, {6, 6, 0}, {0, 4, 0}, {0, 6, 0}};
/* D_801F0398 */
Callback     g_BMagicTemptationFlashStepHandlers[5] ALIGNED(4) = {(Callback)BMagic_TemptationFlashStart, (Callback)BMagic_TemptationFlashRise, (Callback)Effect_CountUpAndStep,
                                                                  (Callback)BMagic_TemptationFlashWait, (Callback)BMagic_TemptationFlashEnd};
/* D_801F03AC */
Callback     g_BMagicTemptationActorStepHandlers[4] ALIGNED(4) = {(Callback)BMagic_TemptationActorUpdate, (Callback)BMagic_TemptationActorPlace, (Callback)BMagic_TemptationActorFly,
                                                                  (Callback)BMagic_TemptationActorEnd};
/* D_801F03BC */
BattleEffect g_BMagicTemptationActors[32] ALIGNED(4)           = {{0}};
